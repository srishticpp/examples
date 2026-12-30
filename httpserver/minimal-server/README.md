# Srishti minimal HTTP server (real-application starter)

A copy-ready starting point for a real Srishti HTTP service. Unlike the other
`examples/httpserver` demos, this one is not a tiny API sample that stops
immediately:

- configuration lives in `config/*.json` and is loaded with `HttpServerConfigLoader`
  — nothing about the listeners is hard-coded in the builder;
- the browser console is mounted from the `server.staticFiles` section, so its
  URL prefix, document root, index file, caching policy, and enablement can be
  changed by environment overlays without recompiling the application;
- **one `server.json` describes the listeners symmetrically**: an HTTP-only default
  that runs without certificates, plus a disabled `https` block (`port: 8443`,
  nested `tls`). `server-tls.example.json` shows the **HTTPS + HTTP/3 server** with
  the plaintext front — flip the two
  `enabled` flags to run **http only, https only, or both** (see
  [Run one listener or both](#run-one-listener-or-both)). With both enabled and no
  explicit `http.mode`, the front runs in **smart** mode: GET/HEAD get a 308 redirect
  to `https://`, body-bearing methods get a 400 `https_required` JSON error — the
  production shape of "port 80 → 443". `builder.buildGroup()` fans the single config
  into an **`HttpServerGroup`** (member 0 the main server, member 1 the front, also
  reachable as `group.mainServer()` / `group.httpFrontServer()`);
- it **starts and keeps running** until you press **Ctrl+C**, then **shuts down
  gracefully** — `group.shutdown()` waits once and then drains all enabled listeners
  concurrently against one deadline, with no signal-handling boilerplate in the app;
- The optional HTTPS + HTTP/3 configuration uses a unique, generated localhost certificate — see
  [Certificates and HTTP/3](#certificates-and-http3) below. The certificate is
  generated, not committed.

## Layout

```
minimal-server/
  CMakeLists.txt        # standalone project (build against an installed SDK)
  README.md
  config/
    server.json         # HTTP-only default; no certificate required
    server-tls.example.json # opt-in HTTPS + HTTP/3 configuration
    server-dev.json     # "dev" overlay for server.json: dev logging + a 2mb body limit
    access/
      users.json.example # template -- copy to users.json and add your own hash
      users.json         # YOUR Basic-auth users (gitignored; no default is shipped)
      roles.json         # roles + URL rules (the admin role guards /metrics and /config)
    tls/
      generate-cert.sh  # creates the self-signed localhost cert (fullchain/privkey.pem)
      generate-cert.bat # Windows equivalent
  static/
    index.html           # single entry point for the browser console
    styles.css           # responsive, dependency-free presentation
    js/
      srishti-ui.js      # tiny DOM renderer + fetch/response utilities
      app.js             # hash-routed pages and endpoint workflows
  com/example/httpserver/minimal/   # the package tree: each header beside its source
    MinimalServer.cpp     # loads config, registers routes, runs until shutdown
    DatabaseSetup.hpp/.cpp  # persistence composition root (pool, schema, beans, seed)
    ResponseWriter.hpp/.cpp # shared writeText / writeJson / jsonEscape helpers
    handler/              # one class per handler
      HelloHandler  EchoHandler  ErrorHandler  HomeHandler   (.hpp + .cpp)
    controller/          # annotated REST controller for /api/users
      UserController.hpp/.cpp  UserController.reflect.cpp
    bean/                # HTTP/JSON bean + its reflection metadata
      UserBean.hpp/.cpp  UserBean.reflect.cpp
    entity/              # flat SDBC ORM persistence model
      UserEntity.hpp/.cpp  UserEntity.reflect.cpp
    request/             # request DTOs (deserialized from the body)
      UserRequest.hpp/.cpp  UserRequest.reflect.cpp
    response/            # response DTOs (serialized to the body)
      UserResponse.hpp/.cpp   UserResponse.reflect.cpp     # {"user":{...}}
      UsersResponse.hpp/.cpp  UsersResponse.reflect.cpp    # {"users":[...]}
      ErrorResponse.hpp/.cpp  ErrorResponse.reflect.cpp    # {"error":"..."}
      MessageResponse.hpp/.cpp MessageResponse.reflect.cpp # {"message":"..."}
    repository/          # data access over the pooled SQL database (sdbc/SQLite)
      UserRepository.hpp/.cpp UserRepository.reflect.cpp   # container-built bean
    service/             # business and transaction boundary
      UserService.hpp/.cpp    UserService.reflect.cpp      # container-built bean
```

Each handler is a small `HttpHandler` subclass in namespace
`com::example::httpserver::minimal::handler` (the shared
`ResponseWriter` helpers stay in the parent `...::minimal` namespace).
`HttpHandler` derives from `DefaultObject`, so a handler only overrides
`handle()` -- it does not need to inherit `DefaultObject` itself. Headers are
referenced by their full package path
(`#include "com/example/httpserver/minimal/handler/EchoHandler.hpp"`),
so only this directory is on the include path -- the same convention a Java
source root follows. Each class with reflection metadata has an
`X.reflect.cpp` beside it, listed among the program's sources; the target calls
`srishti_reflection()`, so the classes register when the program loads and code
includes only the class header.

## Users API (a small CRUD example)

`/api/users` is a layered, reflection-serialized CRUD resource:

| Method + path            | Body            | Success           | Missing id |
|--------------------------|-----------------|-------------------|------------|
| `GET /api/users`         | –               | `200 {"users":[...]}` | –      |
| `GET /api/users/{id}`    | –               | `200 {"user":{...}}`  | `404`  |
| `POST /api/users`        | `UserRequest`   | `201 {"user":{...}}`  | –      |
| `PATCH /api/users/{id}`  | `UserRequest`   | `200 {"user":{...}}`  | `404`  |
| `DELETE /api/users/{id}` | –               | `200 {"message":...}` | `404`  |

The pieces, by package:

- **`bean/UserBean`** -- the HTTP user model (`id`, `name`, `role`): a strict JavaBean --
  a no-arg constructor and a null-state constructor only (no field constructor), so
  values are populated purely through setters, and every accessor guards with
  `this->requireNonNull()` so a null-state instance throws rather than dereferences.
  `bean/UserBean` is the HTTP/JSON representation and `UserBean.reflect.cpp` contains
  only its `SA_JsonProperty(...)` mapping. `entity/UserEntity` is the separate flat
  persistence model; `UserEntity.reflect.cpp` contains `SA_Entity`, `SA_Table`,
  `SA_Id`, `SA_Column`, and `SA_GeneratedValue`. Handlers call
  `UserBean::populateBean(entity)` when preparing responses; the repository remains
  entity-only. `UserBean::getEntity()` provides the reverse conversion when needed.
- **`request/UserRequest`** (`{name, role}`) -- deserialized from the request body
  with `JsonMapper::fromJson<UserRequest>(...)`. It has **no** `SR_CONSTRUCTOR`, so the
  mapper fills it via setters and a partial `PATCH` body (e.g. just `{"role":...}`) is
  accepted.
- **`response/UserResponse`** (`{"user":{...}}`), **`UsersResponse`**
  (`{"users":[...]}`), **`ErrorResponse`** (`{"error":...}`), **`MessageResponse`**
  (`{"message":...}`) -- response envelopes serialized with `JsonMapper::toJson(...)`.
  `UserResponse` wraps a `UserBean`; `UsersResponse` wraps a `List<UserBean>`.
- **`repository/UserRepository`** -- data access backed by the flat **SDBC ORM over
  a pooled, file-backed SQLite database**. `entity/UserEntity.reflect.cpp` supplies
  the ORM table and column mapping. The repository is a **container-built bean**: the
  `ApplicationContext` constructs it (see `UserRepository.reflect.cpp`) with a
  `TransactionalEntityManager` -- the thread-safe, transaction-aware facade from
  `com::srishticpp::sdbc::context`. Inside a service transaction every repository
  call reuses the transaction's one pinned pooled connection; outside a transaction
  each call borrows and returns a pooled connection on its own. No singleton, no
  lock, no owned connection -- concurrency is handled by the pool and the per-thread
  transaction binding. `findById()` returns a null-state `UserEntity` on a miss.
- **`service/UserService`** -- the handler-facing business layer and the
  **transaction boundary**: also a container-built bean, constructed with the
  repository and a `TransactionTemplate`. Every operation runs inside
  `execute([&]() { ... })`, so all repository calls it makes share one pinned
  connection and commit or roll back together; nested `execute` calls join the
  outer transaction. The annotated `UserController` resolves the service through
  the service locator at request time (see below), and the composition root in
  `DatabaseSetup.cpp` (`DatabaseSetup::initialize()`) wires everything: it builds the `PooledDataSource`
  (`sdbc:sqlite:minimal-server.db?busy_timeout=5000` -- file-backed, because a
  plain `:memory:` database is private to each pooled connection), creates the
  schema, calls `SdbcContext::configure(beans, dataSource)` to register the pool +
  transaction infrastructure, registers the repository and service beans, and
  seeds demo users 1, 2, 3 through the service inside one outer
  `TransactionTemplate::execute` (the three saves join it, so seeding is atomic).
  On shutdown `appContext.close()` destroys the beans in reverse creation order
  and closes the pool last, then `ApplicationContext::clearDefault()` detaches
  the global accessor.

**Service locator.** `MinimalServer` installs the built context as the
process-wide default (`appContext.installAsDefault()`), and `UserService` mixes
in `ContextBean<UserService>`, so any code can reach the bean without injection
plumbing:

- `HelloHandler` (`GET /api/hello`) is a plain, non-managed handler with no
  injected dependencies, yet it answers with the live user count via
  `UserService::getInstance().findAll().size()`.
- `UserController` is a **no-arg bean**: instead of a constructor-injected
  `UserService`, each mapped method resolves it through
  `UserService::getInstance()` at request time. The resolution must stay lazy
  (inside the methods, never the constructor): the controller singleton is
  created eagerly at `build()`, *before* `installAsDefault()` runs.

`Beans::get<UserService>()` is the non-intrusive equivalent for classes without
the mixin. Constructor injection remains fully supported (the repository and
service beans are wired that way) -- the locator trades explicit wiring for
reach-from-anywhere convenience.

A handler therefore reads like:

```cpp
UserEntity user = mUsers.findById(id);                    // injected service; null-state on a miss
if (user.isNull()) {
  ErrorResponse error;
  error.setError("user not found"_s);
  ResponseWriter::writeJson(exchange, 404_si, JsonMapper::toJson(error) + "\n"_s);
  return;
}
UserResponse body;
body.setUser(user);                                       // DTOs are populated via setters
ResponseWriter::writeJson(exchange, 200_si, JsonMapper::toJson(body) + "\n"_s);  // {"user":{...}}
```

Routes use the builder's method conveniences -- `get`/`post`/`put`/`patch` and
`del` (the short alias for `deleteRoute`, since `delete` is a C++ keyword):
`ContextControllers::add<UserController>(builder, appContext)` — each mapped
method registers through the same `route()` machinery as a hand-written
handler (`del` remains the short alias for the `deleteRoute` verb on the
builder, since `delete` is a C++ keyword).

Each `*.reflect.cpp` is compiled once, as part of the program, and nothing includes
it: `srishti_reflection(srishti-example-httpserver-minimal)` in `CMakeLists.txt`
makes every `SR_CLASS` in them register when the program loads, and `JsonMapper`
reads the registered descriptions at run time. Serializing a `UserResponse` reaches
the nested `UserBean` the same way, through `bean/UserBean.reflect.cpp`.

See `examples/json/mapper` for the full mapper guide (custom converters, formats,
include policies, aliases).

## Build

### From the Srishti repository (in-tree)

The source is wired into the examples harness as the target
`srishti-example-httpserver-minimal`. Configure the `examples` project against an
installed SDK and build that target, e.g.:

```sh
cmake -S examples -B build/examples \
  -DSrishti_DIR=/path/to/srishti/<version>/cmake
cmake --build build/examples --target srishti-example-httpserver-minimal
```

### As a standalone copied project

Copy the `minimal-server/` directory anywhere and build it on its own, pointing
CMake at the installed SDK's `cmake` directory:

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" `
  -DSrishti_DIR=C:/path/to/srishti/<version>/cmake
cmake --build build --config RelWithDebInfo
```

The Visual Studio 18 generator requires CMake 4.2 or newer. On Windows, use
CMake's native Visual Studio toolchain and `cl.exe`. Do **not**
configure with `-DCMAKE_CXX_COMPILER=.../srishtic.cmd`: `srishtic.cmd` is currently
a standalone compilation driver, not a complete CMake toolchain.

`RelWithDebInfo` is recommended when possible. A Debug application is also
supported, but it intentionally uses the Release SDK ABI (`/MD` and
`_ITERATOR_DEBUG_LEVEL=0`) because installed Srishti libraries are built with that
ABI. Debug application code still retains `/Od` and `/Zi`.

The installed SDK supplies its module Natvis files through
`Srishti::debug_visualizers`, which this example links in CMake. No copied
`Srishti.natvis` file is needed in the example. Visual Studio and supported CLion
LLDB configurations therefore see the same visualizers shipped with the Srishti
libraries; unsupported debuggers ignore them.

The build copies both `config/` and `static/` beside the executable, so IDE
launches (including CLion) can resolve the server configuration, access-control
data, generated TLS files, and browser console assets.

`server.staticFiles` owns the static-file mount. Set `enabled` to `false` to
disable it, change `path` to mount it somewhere such as `/ui`, or register an
exact application handler for `/` when the home page should be dynamic. Exact
routes remain more specific than the configured static prefix.

## Run

### Generate the admin credential

The example ships **no default administrator password**. `/metrics` and `/config`
are guarded by the `admin` role, and the server refuses to start until you create
`config/access/users.json`.

Generate a random password and its Argon2id hash (the first line is the password,
the second is the hash):

```console
$ srishti-httpctl passwd random-hash
9x2Qv7Kt3mNbZr5Hf8Ld1Wj4
$argon2id$v=19$m=19456,t=2,p=1$...
```

Copy the template, paste the hash into `passwordHash`, and keep the password
somewhere safe:

```bash
cp config/access/users.json.example config/access/users.json
# edit config/access/users.json: replace the passwordHash placeholder
srishti-httpctl access validate --users config/access/users.json \
                               --roles config/access/roles.json
```

`users.json` is gitignored so a generated credential is never committed.

**Why there is no shipped default.** A packaged example gets copied, modified,
rebound, and containerized. One demo password would therefore be an
administrator credential present and identical in every installation — and
Argon2id protects the stored *representation*, not a plaintext that is public by
design. Note also that:

- loopback binding lowers exposure but does not make a shared password safe;
- changing `bindAddress` away from `127.0.0.1` requires generating a credential
  **first**;
- a copied example must get its own credential — never reuse one generated for
  another copy.

(Older revisions of this example in the source tree shipped a known demo
password. It has been removed; if you copied that version, rotate it.)

### Start the server

The default `config/server.json` is HTTP-only and requires no OpenSSL, mkcert, or
certificate generation. Run the executable with the copied `config` directory:

```powershell
.\build\RelWithDebInfo\srishti-example-httpserver-minimal.exe `
  .\build\RelWithDebInfo\config
```

It prints the config directory, listener URL, and routes, then serves
until **Ctrl+C**.

## Try it

The default application is served over **HTTP on 8080**:

Open `http://127.0.0.1:8080/` for the framework-free service console. Its
Overview, Users, Playground, and Admin views exercise every route using native
ES modules and a small local DOM/fetch utility—there is no React dependency,
package manager, CDN, or frontend build step. The admin view keeps demo
credentials in memory for the current tab only.

The same endpoints remain directly callable:

```sh
curl http://127.0.0.1:8080/api/hello
curl http://127.0.0.1:8080/api/users
curl http://127.0.0.1:8080/api/users/1
curl -X POST http://127.0.0.1:8080/api/users \
     -d '{"name":"Linus","role":"maintainer"}'     # -> 201 {"user":{"id":4,...}}
curl -X PATCH http://127.0.0.1:8080/api/users/4 \
     -d '{"role":"lead"}'                           # -> 200 {"user":{"id":4,...,"role":"lead"}}
curl -X DELETE http://127.0.0.1:8080/api/users/2
curl -u admin:"$ADMIN_PASSWORD" http://127.0.0.1:8080/metrics   # the password you generated
```

### Run one listener or both

The listeners are declared symmetrically — `server.http { enabled, port, mode }`
and `server.https { enabled, port, tls }` — and `builder.buildGroup()`
builds whatever the config enables. Flip the two `enabled` flags to pick the shape;
nothing else changes:

```jsonc
"http":  { "enabled": true, "port": 8080 },                    // both (TLS example):
"https": { "enabled": true, "port": 8443, "tls": { ... } }    //   smart front + HTTPS main

"http":  { "enabled": false, "port": 8080 },                   // https only:
"https": { "enabled": true, "port": 8443, "tls": { ... } }    //   8080 stays closed

"http":  { "enabled": true, "port": 8080 },                    // http only: plain HTTP server,
"https": { "enabled": false, ... }                             //   tls files ignored, 8443 closed
```

`https.enabled: true` makes valid TLS material **mandatory** (missing/broken
cert/key fails the build — never a silent plaintext fallback); `https.enabled: false`
ignores the nested `tls` block entirely, so stale cert paths cannot fail an
intentionally disabled listener. Disabling both listeners is an error.

### HTTP listener modes

With both listeners enabled an UNSET `http.mode` deliberately defaults to `smart`
so an accidental default can never expose the application over plaintext; on a
standalone http-only server it defaults to `serve` (a classic HTTP server):

| mode            | behavior                                                                        |
|-----------------|----------------------------------------------------------------------------------|
| `serve`         | route requests normally (a plain HTTP server)                                    |
| `smart`         | GET/HEAD → **308** redirect; other methods → **400** `https_required` JSON (TLS example) |
| `redirect`      | answer **308** with `Location: https://{host}:{httpsPort}{uri}` for EVERY method  |
| `httpsRequired` | answer **400** `https_required` JSON for EVERY method; no redirect                |
| `reject`        | close the connection at accept time with no response                             |

For the redirecting/refusing modes the target port tracks the HTTPS main's live bound
port (derived from `server.https`), and an optional `http.redirectTo` template
overrides the target with the tokens `{host}`, `{uri}`, and `{httpsPort}` (e.g.
`"https://secure.example.com{uri}"`). Without an enabled https listener these modes
REQUIRE `redirectTo` (build fails otherwise). A mode other
than `serve` is only valid on a plaintext server — configuring it together with TLS
on the SAME listener fails at build (a TLS server already answers stray plaintext
requests with a clear 400).

Notes:

- `/api/error` intentionally returns HTTP 500.
- `/metrics` and `/config` are protected by **file-based Basic auth**
  (`config/access/users.json` + `roles.json`), and a browser prompts for the
  credential (401 + `WWW-Authenticate`). There is no default password: create
  `users.json` from `users.json.example` with a hash you generate yourself
  (see [Generate the admin credential](#generate-the-admin-credential)).
  Without any access-control rule covering them, these admin endpoints would
  instead fall back to loopback-clients-only with no auth (hidden 404 for
  everyone else).
- `/metrics` defaults to Prometheus text and also supports
  `?format=json`. The browser console's Admin view renders that JSON as live
  connection, request, response, process, and system metric cards while retaining
  the raw response inspector.
- `/api/echo` reflects the request body inside `{"echo":"..."}`; the amount of
  body buffered is bounded by `limits.maxRequestBodyBytes` (2mb in `dev`).
- When the TLS example is enabled, HTTPS responses carry `alt-svc: h3=":8443"`,
  so an HTTP/3-capable client upgrades to HTTP/3 after its first HTTPS request.

### CORS (`server.cors`)

This example serves a same-origin UI and API, so it ships with **no `cors` block** —
CORS headers are unnecessary when the browser loads the app and calls the API from the
same origin. When a browser app on a DIFFERENT origin must call this API, declare the
global policy in `server.json`:

```json
"cors": {
  "enabled": true,
  "allowedOrigins": ["https://app.example.com"],
  "allowedMethods": ["GET", "POST", "PUT", "PATCH", "DELETE"],
  "allowedHeaders": ["Content-Type", "Authorization"],
  "allowCredentials": true,
  "maxAge": "1h"
}
```

The server then validates the request `Origin`, answers browser preflight `OPTIONS`
requests automatically (204, or 403 for a disallowed preflight), adds the proper
`Access-Control-*` headers for allowed origins, and omits them entirely for disallowed
origins. Requests without an `Origin` header (same-origin, curl, server-to-server) are
untouched. `allowCredentials: true` must name specific origins — combining it with
wildcard origins fails validation, and credentialed responses echo the specific allowed
origin rather than `*`.

The config declares the GLOBAL default; application code can replace or disable it per
route group (the effective policy runs before authentication and all other filters):

```cpp
HttpServerCorsOptions adminCors;
adminCors.allowedOrigins(Array<String>::of("https://admin.example.com"_s));

builder.routeGroup("/api/admin"_s).cors(adminCors);                          // override
builder.routeGroup("/internal"_s).cors(HttpServerCorsOptions().enabled(false)); // disable
```

## Graceful shutdown

`main()` blocks on a single call:

```cpp
server.start();
// ... print banner ...
server.shutdown();   // returns once the server has stopped
```

`server.shutdown()` installs process-wide **SIGINT** (Ctrl+C) and **SIGTERM**
(`kill`, and how Docker/Kubernetes/systemd ask a process to stop) handlers, blocks
until one arrives, then **drains in-flight requests** for up to
`server.shutdown.timeout` (config; default `30s`) before force-closing the rest and
returning. `SIGKILL` (`kill -9`) cannot be caught by any program and is not handled.
The hard, immediate `server.stop()` is still available (used mostly by tests).

### Shutting down from an admin endpoint or app code

For a shutdown triggered by an admin screen, an HTTP route, or other application
logic, call **`server.requestShutdown()`** — it is non-blocking and safe to call
from any thread (including a request handler). It wakes the thread parked in
`server.shutdown()`, which performs the drain on its own thread:

```cpp
class AdminShutdownHandler final : public HttpHandler {
 public:
  explicit AdminShutdownHandler(HttpServer server) : dServer_(server) {}

  void handle(HttpExchange exchange) override {
    exchange.response().status(202_si);
    exchange.response().header("content-type"_s, "application/json"_s);
    exchange.response().write("{\"status\":\"shutdown requested\"}\n"_s.getBytes());
    exchange.complete();
    dServer_.requestShutdown();   // non-blocking; shutdown() drains and returns
  }

 private:
  HttpServer dServer_;
};
```

Register it on a protected route (see `AccessControlDemo`) and keep the same
`server.shutdown()` call in `main()` — every trigger (Ctrl+C, `kill`, this endpoint)
converges on the one graceful path.

## Certificates and HTTP/3

TLS and HTTP/3 are demonstrated by `config/server-tls.example.json` — the TLS
material nests inside the `https` block it belongs to:

```json
"https": {
  "enabled": true,
  "port": 8443,
  "http3": { "enabled": true },
  "tls": {
    "certificateFile": "config/tls/fullchain.pem",
    "privateKeyFile":  "config/tls/privkey.pem"
  }
}
```

- The certificate is **generated, not committed** — `config/tls/*.pem` is gitignored
  (never commit a private key). Run `config/tls/generate-cert.sh` (or
  `generate-cert.bat` on Windows) to (re)create `fullchain.pem` + `privkey.pem`. The
  script **prefers [`mkcert`](https://github.com/FiloSottile/mkcert)** when it is
  installed — that produces a **locally-trusted** cert (mkcert installs a local CA into
  the system/browser trust stores), so browsers accept it without a warning **and will
  use HTTP/3** over it. If `mkcert` is absent it falls back to a self-signed `openssl`
  cert, which browsers accept after a warning but will **not** use for HTTP/3 (QUIC
  requires a trusted cert). **Demo only** — never use a cert generated like this in
  production.
- To enable the TLS example, generate your own certificate, then replace
  `config/server.json` with a local copy of `config/server-tls.example.json`.
  Do not commit that local activation or share the generated private key.
- `certificateFile` / `privateKeyFile` are required when TLS is enabled;
  `certificateChainFile` is optional (a `fullchain.pem` that already includes the
  intermediates makes it unnecessary). File paths resolve relative to the working
  directory, which is why the server is started from the `minimal-server` directory.
- For a real cert, replace the two PEM files (e.g. from your CA, or `mkcert localhost`
  for a locally-trusted one). If the private key is encrypted, supply the passphrase
  out-of-band via `privateKeyPasswordEnv` (an env-var name) or `privateKeyPasswordFile`
  — never inline. Inline `privateKeyPassword` / `privateKeyPasswordHash` keys are
  rejected by the config loader.

**HTTP/3.** With `http3.enabled: true` the HTTPS server also opens a QUIC listener on
UDP `8443` and advertises `Alt-Svc: h3=":8443"` on its HTTPS responses. HTTP/3 runs
over QUIC + TLS 1.3, and clients never start on HTTP/3: they make a first request over
HTTPS (HTTP/2 or HTTP/1.1), see the `Alt-Svc` header, then upgrade to HTTP/3 for
subsequent requests. The `http://…:8080` redirect front and any client without
QUIC simply stay on HTTP/1.1/HTTP/2. To exercise HTTP/3 directly you need an
HTTP/3-capable client and a trusted cert, e.g. `curl --http3 https://localhost:8443/api/users`
(browsers reject self-signed certs for QUIC, so use `mkcert` for local testing).

## Configuration reference (this example)

`server.json` — HTTP-only default:

- `schemaVersion: 1`, `bindAddress: "127.0.0.1"`
- `https.enabled: false` — TLS files are ignored and port 8443 remains closed
- `http: { enabled: true, port: 8080 }` — the plaintext HTTP server
- `ping.enabled: true` at `path: "/ping"`
- `staticFiles.enabled: true` mounts the `static` directory at `/`, serves
  `index.html`, and sends `Cache-Control: no-cache`
- `shutdown.timeout: "30s"` — graceful-drain budget for `server.shutdown()`
- `logging.enabled: true`, `destination: "console"`, `format: "text"`
- `metricsEndpoint.enabled: true` at `/metrics`; `configEndpoint.enabled: true` at `/config`
- `accessControl.enabled: true` with `usersFile`/`rolesFile` under `config/access/` —
  the `admin` role guards `/metrics` and `/config` via Basic auth (no credential ships
  with the example; generate one with `srishti-httpctl passwd random-hash`)
- `abuseProtection.mode: "disabled"`
- the opt-in `server-tls.example.json` enables HTTPS and HTTP/3
- no `cors` block — the UI and API share one origin (see [CORS](#cors-servercors))

`GET /config` returns the same complete nested `server` schema generated by
`srishti-httpctl server config default`, populated with the effective values held by the
running server. Live-only values such as the bound port and worker state are under the sibling
`runtime` object. TLS key material and credentials are never included.

`server-dev.json` (only overrides `server.json`, merged on top when environment is `dev`):

- `logging.profile: "development"`
- `limits.maxRequestBodyBytes: "2mb"`
- `accessControl.requireTls: false` — permits the loopback-only HTTP demo to use
  Basic auth without TLS; never use this opt-out on a non-development listener

The environment is fixed to `dev` in `MinimalServer.cpp`; the loader also honors the
`SRISHTI_HTTPSERVER_ENV` environment variable / `srishti.httpserver.env` system
property when an example does not set one explicitly.
