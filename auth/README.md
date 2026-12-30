# auth examples

## Module purpose

Authentication and authorization contracts

## Required installation feature

Install the SDK with the `auth` feature selected; these examples are then staged under `<version>/examples/auth/`.

## Primary namespace

`com::srishticpp::auth`

## Start here

[`com/example/auth/authorization/AuthorizationDemo.cpp`](com/example/auth/authorization/AuthorizationDemo.cpp) — decide what an authenticated caller is allowed to do.

## Examples by capability

### authorization

Who the caller is, and whether they may do the thing. Needs nothing but the auth module.

- [`com/example/auth/authorization/AuthorizationDemo.cpp`](com/example/auth/authorization/AuthorizationDemo.cpp) — decide what an authenticated caller is allowed to do.

### postgresdeployment

Postgresql-authenticated, permission-gated ssh deployment example.

- [`com/example/auth/postgresdeployment/PostgresDeploymentDemo.cpp`](com/example/auth/postgresdeployment/PostgresDeploymentDemo.cpp) — PostgreSQL-authenticated, permission-gated SSH deployment example. _(needs a reachable server; needs credentials)_

## APIs demonstrated

`AccountStatusChecker`, `Authentication`, `AuthenticationContext`, `AuthenticationMethod`, `AuthenticationProvider`, `AuthenticatorBuilder`, `AuthorizationDecision`, `AuthorizationManager`, `BadCredentialsException`, `BearerTokenCredentials`, `HashSet`, `PasswordEncoder`, `Permission`, `PermissionRequirement`, `Principal`, `Role`, `UsernamePasswordCredentials`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/auth/postgresdeployment/PostgresDeploymentDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_AUTH_PASSWORD`, `SRISHTI_AUTH_USERNAME`, `SRISHTI_EXTERNAL_ACCESS_TOKEN`, `SRISHTI_POSTGRES_TEST_URL`, `SRISHTI_SSH_DEMO_COMMAND`, `SRISHTI_SSH_DEMO_HOST`, `SRISHTI_SSH_DEMO_USER`.

## Notes

`com/example/auth/authorization/` is in-process and always builds. `com/example/auth/postgresdeployment/` is an application-shaped example that additionally needs the PostgreSQL Client and SSH Client features, and is skipped when they are not installed.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target AuthAuthorizationDemo
../build/auth/AuthAuthorizationDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/auth/AuthAuthorizationDemo` becomes `../build/auth/Release/AuthAuthorizationDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/auth/authorization/AuthorizationDemo.cpp -o AuthAuthorizationDemo && ./AuthAuthorizationDemo
```
