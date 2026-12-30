# oauth examples

## Module purpose

OAuth 2.0 and OpenID Connect sign-in and tokens

## Required installation feature

Install the SDK with the `oauth` feature selected; these examples are then staged under `<version>/examples/oauth/`.

## Primary namespace

`com::srishticpp::oauth`

## Start here

[`com/example/oauth/OAuthDemo.cpp`](com/example/oauth/OAuthDemo.cpp) — discover a provider, sign in through the browser or with a device code, and check the ID token.

## Examples by capability

### oauth

Everything this module does; it is small enough to keep flat.

- [`com/example/oauth/OAuthDemo.cpp`](com/example/oauth/OAuthDemo.cpp) — discover a provider, sign in through the browser or with a device code, and check the ID token. _(needs a reachable server; needs credentials)_

## APIs demonstrated

`AuthorizationRequest`, `DeviceAuthorization`, `IdToken`, `OAuthClient`, `OAuthException`, `OAuthProvider`, `TokenResponse`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`net`](../net/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/oauth/OAuthDemo.cpp` — needs a reachable server, and credentials.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target OAuthDemo
../build/oauth/OAuthDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/oauth/OAuthDemo` becomes `../build/oauth/Release/OAuthDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/oauth/OAuthDemo.cpp -o OAuthDemo && ./OAuthDemo
```
