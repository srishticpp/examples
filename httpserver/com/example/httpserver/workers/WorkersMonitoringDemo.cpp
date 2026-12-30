// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: observing a worker fleet -- health counters, crash
// reports, and reacting to supervisor log events.
//
// A supervisor gives you three live health counters on HttpServer:
//   activeProcessWorkerCount()   workers alive right now
//   failedProcessWorkerCount()   slots disabled after exhausting their
//                                restart budget
//   processWorkerRestartCount()  total restarts performed -- a steadily
//                                growing value flags an unstable fleet even
//                                while the active count looks healthy
//
// The supervisor also narrates fleet health through the
// `com.srishticpp.net.http.server.worker` logger: a crash report per worker
// exit (decoded cause + stderr tail), a warning when a live worker stops
// sending its liveness heartbeat for ~15s ("sent no heartbeat for" -- a hung
// worker), an info notice when the heartbeat resumes, and an explicit
// "no workers left" error when every slot has been disabled. This demo
// attaches a LogHandler to that stream and *reacts* to a crash report the
// same way an application would page an operator -- no log scraping.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/log/LogHandler.hpp"
#include "com/srishticpp/log/LogManager.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/example/httpserver/workers/DieHandler.hpp"
#include "com/example/httpserver/workers/PidHandler.hpp"
#include "com/example/httpserver/workers/LogWatch.hpp"
#include "com/example/httpserver/workers/WorkerProbe.hpp"

using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::log;

namespace com::example::httpserver::workers {

/// Observes a worker fleet through its health counters and log events.
class WorkersMonitoringDemo {
public:
   static void main(const Array<String>& args) {
      // Every worker re-runs this main() and must bind the same port, so the
      // supervisor probes a free port once and hands it to its workers through
      // workers(...).command() argv -- config-by-argument, no environment mutation.
      const sint port =
         args.length() > 0 ? Integer::parseInt(args[0]) : WorkerProbe::probeFreePort();

      Array<String> workerArgv = Array<String>::of(Process::currentExecutablePath(), String::valueOf(port));

      HttpServer server =
         HttpServer::newBuilder()
         .port(port)
         .http(HttpServerHttpOptions().workers(
                  HttpServerWorkerOptions()
                  .count(2_si)
                  .command(workerArgv)
                  .restartBackoff(Duration::ofMillis(50_sl),
                                  Duration::ofMillis(200_sl))))
         .get("/pid"_s,
              SafePointer<HttpHandler>(SafePointer<PidHandler>::create()))
         .get("/die"_s,
              SafePointer<HttpHandler>(SafePointer<DieHandler>::create()))
         .build();

      server.start();

      // Worker role: serve until the supervisor stops this process.
      if (!System::getEnv("SRISHTICPP_HTTPSERVER_WORKER"_s).isNull()) {
         while (server.isRunning()) {
            Thread::sleep(100_sl);
         }
         return;
      }

      // Supervisor role: attach the log watch *alongside* the console handler so
      // the supervisor's monitoring messages stay visible on the terminal.
      SafePointer<LogWatch> watch = SafePointer<LogWatch>::create();
      LogManager::addHandler(SafePointer<LogHandler>(watch));

      System::out.println("supervisor up on port "_s + server.port());
      const String firstPid = WorkerProbe::awaitHttpGet(port, "/pid"_s);
      printCounters(server, "after startup"_s);

      // Kill one worker and react to the supervisor's crash report: it carries
      // the decoded exit cause, the worker's stderr tail, the restart budget
      // consumed so far, and the action taken.
      System::out.println("\n-- GET /die terminates one worker --"_s);
      (void)WorkerProbe::httpGet(port, "/die"_s);

      const String report = watch->awaitMessage("action=restart"_s, 15000_sl);
      if (!report.isNull()) {
         System::out.println("crash report observed:\n"_s + report);
      }
      (void)WorkerProbe::awaitHttpGet(port, "/pid"_s); // service answered throughout
      const slong restartDeadline = System::currentTimeMillis() + 15000_sl;
      while (server.processWorkerRestartCount() == 0_sl &&
             System::currentTimeMillis() < restartDeadline) {
         Thread::sleep(50_sl);
      }
      printCounters(server, "\nafter crash + respawn"_s);

      // Not shown live here (it needs an externally frozen process): a worker
      // that stays alive but stops heartbeating draws
      //   "worker slot=N pid=P sent no heartbeat for X ms; ... may be hung"
      // after ~15s, and "heartbeat resumed" on recovery. Alert on the former and
      // on "no workers left" exactly as this demo alerted on the crash report.
      server.shutdownGracefully(Duration::ofSeconds(5_sl));
      System::out.println("\nstopped, running = "_s + server.isRunning());
      if (firstPid.isNull()) {
         throw Throwable("no worker ever answered"_s);
      }
   }

private:
   // Prints the supervisor's three fleet-health counters at one moment.
   static void printCounters(const HttpServer& server, const String& moment) {
      System::out.formatln(
         "{}: active={} failed={} restarts={}"_s,
         moment, server.activeProcessWorkerCount(), server.failedProcessWorkerCount(),
         server.processWorkerRestartCount());
   }
};
} // namespace com::example::httpserver::workers

SRISHTI_MAIN(com::example::httpserver::workers::WorkersMonitoringDemo)
