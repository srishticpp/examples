// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: workers(...).command() -- spawning workers when main() cannot
// simply be re-run from the top.
//
// By default a supervisor re-executes the current program with *no arguments*
// and relies on the re-run main() reaching start(). Many real programs cannot
// do that: they parse subcommands, require flags, or do other work before the
// server exists. workers(...).command() takes the exact argv to spawn instead --
// element 0 is the executable, the rest are arguments -- so the worker enters
// the right code path deliberately.
//
// This demo is such a program: run bare it acts as a small CLI whose "serve"
// subcommand drives the supervisor, and the supervisor spawns workers as
// `<self> serve` -- the same subcommand -- so each child parses argv exactly
// like a human invocation would, then start() sees the worker environment
// marker and takes the worker role.
#include "com/srishticpp/lang/Main.hpp"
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
#include "com/example/httpserver/workers/PidHandler.hpp"
#include "com/example/httpserver/workers/WorkerProbe.hpp"

using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {

/// A minimal CLI whose `serve` subcommand starts a worker fleet.
class WorkersCommandDemo {
public:
   static void main(const Array<String>& args) {
      // A minimal CLI: only the `serve` subcommand starts a server. A bare
      // default re-exec would land in the usage path below and never reach
      // start() -- that is why the supervisor must spawn workers through
      // workers(...).command() with the subcommand spelled out.
      if (args.length() > 0 && args[0].equals("serve"_s)) {
         const sint port =
            args.length() >= 2 ? Integer::parseInt(args[1]) : WorkerProbe::probeFreePort();
         if (runServe(port) != 0_si) {
            throw Throwable("serve subcommand failed"_s);
         }
         return;
      }
      System::out.println("usage: WorkersCommandDemo serve [port]"_s);
      System::out.println(
         "(no subcommand given; running `serve` so the demo is self-contained)"_s);
      if (runServe(WorkerProbe::probeFreePort()) != 0_si) {
         throw Throwable("serve subcommand failed"_s);
      }
   }

private:
   // The "serve" subcommand: identical in the supervisor and in every worker.
   // The worker environment marker -- not argv -- decides which role start()
   // takes; argv only gets the process *to* start().
   static sint runServe(sint port) {
      // Spawn workers as `<self> serve <port>`: exactly how a human starts this
      // server, with the shared port spelled out.
      Array<String> command = Array<String>::of(Process::currentExecutablePath(),
                                                "serve"_s,
                                                String::valueOf(port));

      HttpServer server =
         HttpServer::newBuilder()
         .port(port)
         .http(HttpServerHttpOptions().workers(
                  HttpServerWorkerOptions().count(2_si).command(command)))
         .get("/pid"_s,
              SafePointer<HttpHandler>(SafePointer<PidHandler>::create()))
         .build();

      server.start();

      // Worker role: serve until the supervisor stops this process.
      if (!System::getEnv("SRISHTICPP_HTTPSERVER_WORKER"_s).isNull()) {
         while (server.isRunning()) {
            Thread::sleep(100_sl);
         }
         return(0_si);
      }

      // Supervisor role.
      System::out.formatln(
         "supervisor up on port {}; workers spawned as: {} {} {}"_s,
         server.port(), command[0_si], command[1_si], command[2_si]);
      const String pid = WorkerProbe::awaitHttpGet(port, "/pid"_s);
      System::out.formatln(
         "served by worker pid {}, live workers = {}"_s,
         pid, server.activeProcessWorkerCount());

      server.shutdownGracefully(Duration::ofSeconds(5_sl));
      System::out.println("stopped, running = "_s + server.isRunning());
      return(pid.isNull() ? 1_si : 0_si);
   }
};
} // namespace com::example::httpserver::workers

SRISHTI_MAIN(com::example::httpserver::workers::WorkersCommandDemo)
