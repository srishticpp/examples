// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: graceful shutdown of a worker fleet -- in-flight
// requests finish, then the workers exit cleanly.
//
// shutdownGracefully(timeout) on a supervisor sends every worker a shutdown
// command over its stdin control channel; each worker stops accepting new
// connections, drains its in-flight exchanges (up to the timeout), and exits
// with code 0 -- the supervisor logs those exits as `cause=normal` instead of
// crash reports. Stragglers that outlive the timeout are killed after a short
// grace period, so shutdown time is bounded no matter what a handler does.
//
// This demo starts a deliberately slow request, then calls
// shutdownGracefully() while that request is still running: the response
// arrives complete (the drain waited for it), and the whole shutdown stays
// well under timeout + grace. Compare stop(), which kills the workers
// outright and would abort the in-flight request.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/example/httpserver/workers/SlowHandler.hpp"
#include "com/example/httpserver/workers/PidHandler.hpp"
#include "com/example/httpserver/workers/WorkerProbe.hpp"

using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {

/// Shuts a worker fleet down while a request is still in flight.
class WorkersGracefulShutdownDemo {
public:
   static void main(const Array<String>& args) {
      const sint port =
         args.length() > 0 ? Integer::parseInt(args[0]) : WorkerProbe::probeFreePort();

      Array<String> workerArgv = Array<String>::of(Process::currentExecutablePath(), String::valueOf(port));

      HttpServer server =
         HttpServer::newBuilder()
         .port(port)
         .http(HttpServerHttpOptions().workers(
                  HttpServerWorkerOptions().count(2_si).command(workerArgv)))
         .get("/pid"_s,
              SafePointer<HttpHandler>(SafePointer<PidHandler>::create()))
         .get("/slow"_s,
              SafePointer<HttpHandler>(SafePointer<SlowHandler>::create()))
         .build();

      server.start();

      // Worker role: serve until the supervisor's shutdown command arrives on
      // stdin (the framework handles it; this loop just keeps main() alive).
      if (!System::getEnv("SRISHTICPP_HTTPSERVER_WORKER"_s).isNull()) {
         while (server.isRunning()) {
            Thread::sleep(100_sl);
         }
         return;
      }

      // Supervisor role.
      System::out.println("supervisor up on port "_s + server.port());
      if (WorkerProbe::awaitHttpGet(port, "/pid"_s).isNull()) {
         System::out.println("workers never became ready"_s);
         throw Throwable("workers never became ready"_s);
      }

      // Start a slow request, then shut down while it is still in flight.
      SafePointer<Atomic<sbool> > slowCompleted =
         SafePointer<Atomic<sbool> >::create(false);
      SafePointer<Thread> slowRequest = Thread::of(
         [port, slowCompleted]() mutable {
            // Generous socket timeout: the response arrives after ~1.5s of work.
            const String body = WorkerProbe::httpGet(port, "/slow"_s, 8000_si);
            slowCompleted->set(!body.isNull() &&
                               body.contains("slow work finished"_s));
         },
         "demo-slow-request"_s);
      slowRequest->start();
      Thread::sleep(300_sl); // let the request reach the handler

      System::out.println("shutting down gracefully with a request in flight..."_s);
      const slong startedAt = System::currentTimeMillis();
      server.shutdownGracefully(Duration::ofSeconds(5_sl));
      const slong elapsed = System::currentTimeMillis() - startedAt;

      slowRequest->join();
      System::out.println("in-flight request completed = "_s +
                          slowCompleted->get());
      System::out.println("shutdown took "_s + elapsed +
                          " ms (bounded by timeout + kill grace)"_s);
      System::out.println("running = "_s + server.isRunning());

      // The workers exited with code 0; the supervisor logged their exits as
      // `cause=normal` info lines, not crash reports.
      if (!(slowCompleted->get() && !server.isRunning())) {
         throw Throwable("graceful shutdown did not complete cleanly"_s);
      }
   }
};
} // namespace com::example::httpserver::workers

SRISHTI_MAIN(com::example::httpserver::workers::WorkersGracefulShutdownDemo)
