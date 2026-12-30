// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: a copy-ready starter for a real application.
//
// Unlike HelloDemo (a tiny API demo that binds an ephemeral port and stops
// immediately), this
// example is the shape you copy into a service:
//
//   * configuration lives in config/*.json, loaded through HttpServerConfigLoader
//     -- not hard-coded in the builder;
//   * persistence is container-managed: DatabaseSetup::configure() registers
//     the pooled SQLite data source, schema, transaction infrastructure, and
//     the UserRepository/UserService beans into a caller-owned builder; the
//     UserController bean joins them, and seedDemoUsers() populates the demo
//     rows -- no singletons, no hand wiring;
//   * the built context is installed as the process-wide default, so beans are
//     reachable through the service locator: UserService::getInstance() serves
//     both the plain non-managed HelloHandler and the no-arg UserController,
//     whose methods resolve the service lazily at request time;
//   * ONE server.json describes the listeners symmetrically: an "https" block
//     (enabled, port 8443, nested tls) and an "http" block (enabled, port 8080) --
//     flip the two enabled flags to run http only, https only, or both. With both
//     enabled and no explicit http.mode the front runs in SMART mode: GET/HEAD
//     redirect to https, body-bearing methods get a 400 https_required JSON error.
//     buildGroup() fans the single config into an HttpServerGroup whose
//     start()/shutdown() drive every listener as one coordinated lifecycle;
//   * it starts and KEEPS RUNNING until you press Ctrl+C, then stops gracefully
//     and closes the ApplicationContext, which destroys the beans and closes the
//     connection pool last.
//
// The /api/users REST resource is one annotated UserController (see
// controller/UserController.hpp) registered through ContextControllers; the
// remaining routes are explicit handlers, each its own file under handler/
// -- handlers stay the low-level universal API, controllers are optional
// declarative sugar on the same routing engine.
//
// Run it, then curl the routes (see README.md).
#include "com/srishticpp/context/ApplicationContext.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerBuilder.hpp"
#include "com/srishticpp/http/server/HttpServerConfigLoader.hpp"
#include "com/srishticpp/http/server/HttpServerGroup.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/srishticpp/http/server/controller/ContextControllers.hpp"

#include "com/example/httpserver/minimal/DatabaseSetup.hpp"
#include "com/example/httpserver/minimal/controller/UserController.hpp"
#include "com/example/httpserver/minimal/handler/EchoHandler.hpp"
#include "com/example/httpserver/minimal/handler/ErrorHandler.hpp"
#include "com/example/httpserver/minimal/handler/HelloHandler.hpp"

using com::srishticpp::io::File;
using com::srishticpp::time::Duration;
using namespace com::srishticpp::context;
using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer, Array and primitives.
using namespace com::srishticpp::lang;

using com::srishticpp::http::server::controller::ContextControllers;

namespace com::example::httpserver::minimal {
using controller::UserController;
using handler::EchoHandler;
using handler::ErrorHandler;
using handler::HelloHandler;

/// The application: loads config, wires the container and serves until Ctrl+C.
class MinimalServer {
public:
   static void main(const Array<String>& args) {
      // Config directory: the first argument if given, else ./config (relative to
      // the working directory).
      const String configDir = args.length() > 0 ? args[0] : "config"_s;

      // Checked before any other startup work so the operator gets the instruction
      // rather than a file-not-found from deep inside the config loader.
      requireAdminCredential(configDir);

      // Persistence composition root: DatabaseSetup registers the pool, schema,
      // and persistence beans into a caller-owned builder -- register any further
      // application beans here before build(), then seed the demo data.
      ApplicationContextBuilder beans;

      DatabaseSetup::configure(beans);
      beans.registerSingleton<UserController>();
      ApplicationContext appContext = beans.build();

      // Service locator: installing the context as the process-wide default lets
      // code reach beans through UserService::getInstance() / Beans::get<T>()
      // instead of injection -- used by the non-managed HelloHandler and by the
      // no-arg UserController (which resolves the service lazily per request,
      // since this install necessarily happens AFTER the eager bean creation in
      // build()).
      appContext.installAsDefault();

      DatabaseSetup::seedDemoUsers(appContext);

      // ONE config describes the listeners symmetrically: server.json's "https" block
      // defines the HTTPS + HTTP/3 server (port 8443, nested tls), and its "http"
      // block adds the plaintext front (port 8080, smart mode by default). buildGroup()
      // fans that single configuration into an HttpServerGroup -- whichever listeners
      // the config enables; the front's redirect Location tracks the main server's
      // bound port automatically.
      HttpServerConfigLoader loader =
         HttpServerConfigLoader().configDir(File(configDir)).environment("dev"_s);
      HttpServerBuilder builder = loader.newBuilder();

      registerAppRoutes(builder, appContext);
      HttpServerGroup group = builder.buildGroup();

      group.start();

      System::out.println("config dir  = "_s + configDir);
      System::out.println("database    = minimal-server.db (pooled, container-managed)"_s);
      // Protocol-accurate banner for every shape: the main member may be TLS or
      // plaintext, and the front only exists when both listeners are enabled.
      const HttpServer mainServer  = group.mainServer();
      const HttpServer frontServer = group.httpFrontServer();

      if (mainServer.isTls()) {
         System::out.println("https + h3  = https://127.0.0.1:"_s + mainServer.port() +
                             "  (Alt-Svc advertises HTTP/3 on the same port over UDP)"_s);
      } else {
         System::out.println("http        = http://127.0.0.1:"_s + mainServer.port() +
                             "  (plaintext)"_s);
      }
      if (!frontServer.isNull()) {
         System::out.println("http front  = http://127.0.0.1:"_s + frontServer.port() +
                             "  (smart: GET/HEAD redirect to https, other methods get a "_s
                             "JSON error)"_s);
      }
      System::out.println("routes      = GET / (web console)  /ping  /api/hello  /api/users  "
                          "/api/users/{id}  /api/error"_s);
      System::out.println("              POST /api/users  /api/echo   "
                          "PATCH|DELETE /api/users/{id}   GET /metrics  /config"_s);
      System::out.println("press Ctrl+C to stop"_s);

      // Block until Ctrl+C (SIGINT) or SIGTERM, then drain BOTH listeners concurrently
      // against one deadline -- a single coordinated graceful stop.
      group.shutdown();

      // Explicit shutdown sequence: close() destroys the beans in reverse creation
      // order (the pool lifecycle bean runs last and closes the connection pool),
      // then clearDefault() detaches the global accessor so the service locator
      // cannot hand out the closed context.
      appContext.close();
      ApplicationContext::clearDefault();

      System::out.println("stopped"_s);
   }

private:
   // The example deliberately ships NO administrator credential. A packaged example is
   // copied, modified, rebound, and containerized, so one shared demo password would
   // become a credential present in every installation -- and Argon2id does not help
   // when the plaintext is public and identical everywhere. Fail with instructions
   // instead of inventing a default.
   static void requireAdminCredential(const String& configDir) {
      const File users(File(configDir), "access/users.json"_s);

      if (users.isFile()) {
         return;
      }
      System::err.println(""_s);
      System::err.println("No HTTP server users are configured."_s);
      System::err.println(""_s);
      System::err.println("  "_s + users.getPath() + " does not exist."_s);
      System::err.println("  The example intentionally does not ship a default password."_s);
      System::err.println(""_s);
      System::err.println("Create one (prints a random password, then its Argon2id hash):"_s);
      System::err.println(""_s);
      System::err.println("  srishti-httpctl passwd random-hash"_s);
      System::err.println(""_s);
      System::err.println("Copy access/users.json.example to access/users.json, put the hash in"_s);
      System::err.println("\"passwordHash\", and keep the password somewhere safe -- it guards"_s);
      System::err.println("/metrics and /config. Then verify the files:"_s);
      System::err.println(""_s);
      System::err.formatln(
         "  srishti-httpctl access validate --users {} --roles {}"_s,
         users.getPath(), File(File(configDir), "access/roles.json"_s).getPath());
      System::err.println(""_s);
      System::err.println("Binding to anything other than 127.0.0.1 requires a credential you"_s);
      System::err.println("generated yourself; never reuse one from a copied example."_s);
      System::err.println(""_s);
      System::exit(2_si);
   }

   // Registers the application's routes on a builder. Called for both listeners so
   // the HTTP and HTTPS servers expose the same API. The /api/users REST resource
   // is one annotated UserController: ContextControllers resolves the
   // container-owned bean, and every mapped method becomes an ordinary handler
   // route. The remaining routes stay explicit handlers -- both styles coexist on
   // one routing engine.
   static void registerAppRoutes(HttpServerBuilder& builder, const ApplicationContext& beans) {
      builder.get("/api/hello"_s, SafePointer<HttpHandler>(SafePointer<HelloHandler>::create()))
      .post("/api/echo"_s, SafePointer<HttpHandler>(SafePointer<EchoHandler>::create()))
      .get("/api/error"_s, SafePointer<HttpHandler>(SafePointer<ErrorHandler>::create()));
      ContextControllers::add<UserController>(builder, beans);
   }
};
} // namespace com::example::httpserver::minimal

SRISHTI_MAIN(com::example::httpserver::minimal::MinimalServer)
