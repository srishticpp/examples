// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: worker restart budgets -- when a worker keeps dying,
// stop restarting it and say so loudly.
//
// A worker that crashes at startup would restart-loop forever without a
// budget. workers(...) restartLimit(maxRestarts, window) bounds it: each slot may
// restart at most maxRestarts times within the sliding window; the delay
// between restarts doubles from workers(...).restartBackoff()'s initial value up to
// its cap, and a worker that stays up long enough earns a fresh budget. When
// a slot exhausts the budget the supervisor logs a final crash report
// (decoded exit cause + the worker's last stderr lines) and disables the
// slot; the remaining workers keep serving. When the *last* slot is disabled
// the supervisor logs an explicit "no workers left" error -- the signal an
// operator alerts on -- while isRunning() stays true (the supervisor itself
// is alive and still owns cleanup).
//
// This demo's workers exit immediately on purpose, so both slots burn their
// budget within a second or two. Watch the console for:
//   - per-exit crash reports (exit=7, restartsInWindow=n/2, action=restart)
//   - the stderr tail carrying each worker's dying words
//   - the final give-up reports and the all-workers-down error
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Runtime.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/log/LogHandler.hpp"
#include "com/srishticpp/log/LogManager.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/example/httpserver/workers/NeverHandler.hpp"
#include "com/example/httpserver/workers/LogWatch.hpp"

using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::log;

namespace com::example::httpserver::workers {

/// Shows a restart budget disabling workers that keep crashing.
class WorkersRestartBudgetDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Worker role: simulate a service broken at startup (bad config, missing
      // dependency, corrupted state). The stderr line lands in the supervisor's
      // crash report as the stderr tail.
      if (!System::getEnv("SRISHTICPP_HTTPSERVER_WORKER"_s).isNull()) {
         System::err.println(
            "fatal: demo worker refusing to start (simulated startup crash)"_s);
         System::err.flush();
         Runtime::getRuntime().exit(7_si);
      }

      // Supervisor role: a tight budget so the demo converges in seconds. Real
      // services keep the defaults (5 restarts / 60s) or size the window to how
      // long a bad deploy needs to be noticed.
      HttpServer server =
         HttpServer::newBuilder()
         .port(18742_si)     // any explicit port; nothing ever binds it here
         .http(HttpServerHttpOptions().workers(
                  HttpServerWorkerOptions()
                  .count(2_si)
                  .restartLimit(2_si, Duration::ofSeconds(30_sl))
                  .restartBackoff(Duration::ofMillis(50_sl),
                                  Duration::ofMillis(100_sl))))
         .handler(SafePointer<HttpHandler>(SafePointer<NeverHandler>::create()))
         .build();

      SafePointer<LogWatch> watch = SafePointer<LogWatch>::create();
      LogManager::addHandler(SafePointer<LogHandler>(watch));

      server.start();
      System::out.println("supervisor up; workers will crash-loop on purpose"_s);

      // Each slot: initial spawn + 2 budgeted restarts, then give-up. Disabling
      // the second (last) slot triggers the all-workers-down error.
      const sbool fleetDown =
         !watch->awaitMessage("no workers left"_s, 20000_sl).isNull();

      System::out.println("fleet-down error logged = "_s + fleetDown);
      System::out.println("failed workers  = "_s +
                          server.failedProcessWorkerCount()); // 2: both disabled
      System::out.println("total restarts  = "_s +
                          server.processWorkerRestartCount()); // 2 per slot = 4
      System::out.println("still running   = "_s + server.isRunning() +
                          " (supervisor alive; workers are not)"_s);

      server.stop();
      System::out.println("stopped, running = "_s + server.isRunning());
      if (!fleetDown) {
         throw Throwable("no workers left error never logged"_s);
      }
   }
};
} // namespace com::example::httpserver::workers

SRISHTI_MAIN(com::example::httpserver::workers::WorkersRestartBudgetDemo)
