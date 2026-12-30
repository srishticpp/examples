// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: crash-proof serving with multi-process workers.
//
// workers(N) turns start() into a *supervisor* that re-executes this same
// program N times; each child detects the worker environment marker
// (SRISHTICPP_HTTPSERVER_WORKER) and serves the same port -- bound per-worker
// with SO_REUSEPORT on Linux/macOS, or handed to each worker by the supervisor
// on Windows (which has no SO_REUSEPORT). The supervisor logs a crash report
// per worker exit (decoded exit cause -- the signal name on POSIX, the NTSTATUS
// name on Windows -- plus a stderr tail carrying the worker's last output) and
// restarts crashed workers with bounded exponential backoff -- so the fatal
// failure this demo triggers on purpose kills one worker process, never the
// service.
//
// Both roles run this same main(): the supervisor process drives the demo
// (waits for workers, requests /pid, crashes a worker via /crash, shows the
// service still answering, then shuts down gracefully), while each worker
// process simply serves until the supervisor tells it to stop.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/example/httpserver/workers/PidHandler.hpp"

#include "com/example/httpserver/workers/CrashHandler.hpp"
#include "com/example/httpserver/workers/WorkerProbe.hpp"

using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {

/// Runs a supervised worker fleet and survives a worker crash.
class WorkersDemo {
public:
   static void main(const Array<String>& args) {
      const sint port =
         args.length() > 0 ? Integer::parseInt(args[0]) : WorkerProbe::probeFreePort();

      Array<String> workerArgv = Array<String>::of(Process::currentExecutablePath(), String::valueOf(port));

      // The identical builder runs in the supervisor and in every worker; the
      // worker environment marker decides which role start() takes.
      HttpServer server =
         HttpServer::newBuilder()
         .port(port)     // workers share one explicit port (port 0 is rejected)
         // Workers are a per-listener group; a plaintext single-listener server is
         // governed by the http group.
         .http(HttpServerHttpOptions().workers(
                  HttpServerWorkerOptions()
                  .count(2_si)
                  .command(workerArgv)
                  .restartBackoff(Duration::ofMillis(50_sl),
                                  Duration::ofMillis(200_sl))))
         .get("/pid"_s,
              SafePointer<HttpHandler>(SafePointer<PidHandler>::create()))
         .get("/crash"_s,
              SafePointer<HttpHandler>(SafePointer<CrashHandler>::create()))
         .build();

      server.start();

      // Worker role: the framework owns stdin (control channel + orphan
      // protection); just serve until the supervisor stops this process.
      if (!System::getEnv("SRISHTICPP_HTTPSERVER_WORKER"_s).isNull()) {
         while (server.isRunning()) {
            Thread::sleep(100_sl);
         }
         return;
      }

      // Supervisor role from here on.
      System::out.println("supervisor up, port "_s + server.port() +
                          ", waiting for workers..."_s);
      const String firstPid = WorkerProbe::awaitHttpGet(port, "/pid"_s);
      System::out.println("served by worker pid "_s + firstPid);
      System::out.println("live workers = "_s + server.activeProcessWorkerCount());

      System::out.println("crashing one worker via GET /crash ..."_s);
      (void)WorkerProbe::httpGet(port, "/crash"_s); // connection dies with the worker

      // The service keeps answering while the supervisor logs the crash report
      // (decoded signal + stderr stack trace) and respawns the dead slot.
      const String pidAfterCrash = WorkerProbe::awaitHttpGet(port, "/pid"_s);
      System::out.println("still serving after the crash, pid "_s + pidAfterCrash);
      System::out.println("failed workers = "_s + server.failedProcessWorkerCount());

      server.shutdownGracefully(Duration::ofSeconds(5_sl));
      System::out.println("stopped, running = "_s + server.isRunning());
   }
};
} // namespace com::example::httpserver::workers

SRISHTI_MAIN(com::example::httpserver::workers::WorkersDemo)
