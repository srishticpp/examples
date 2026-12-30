# httpclient examples

## Module purpose

HTTP client requests, responses and connections

## Required installation feature

Install the SDK with the `httpclient` feature selected; these examples are then staged under `<version>/examples/httpclient/`.

## Primary namespace

`com::srishticpp::http::client`

## Start here

[`com/example/httpclient/requests/GetDemo.cpp`](com/example/httpclient/requests/GetDemo.cpp) — perform a synchronous HTTP GET and print the result.

## Examples by capability

### authentication

Prove who the caller is before the request proceeds.

- [`com/example/httpclient/authentication/BasicAuthDemo.cpp`](com/example/httpclient/authentication/BasicAuthDemo.cpp) — answering HTTP authentication challenges. _(needs a reachable server)_

### caching

Reuse a previous response instead of repeating the round trip.

- [`com/example/httpclient/caching/CacheDemo.cpp`](com/example/httpclient/caching/CacheDemo.cpp) — caching responses to avoid repeat round-trips. _(needs a reachable server)_

### cookies

Keep session cookies across requests.

- [`com/example/httpclient/cookies/CookieDemo.cpp`](com/example/httpclient/cookies/CookieDemo.cpp) — automatic cookie handling with a CookieManager. _(needs a reachable server)_

### requests

Build and send a request.

- [`com/example/httpclient/requests/GetDemo.cpp`](com/example/httpclient/requests/GetDemo.cpp) — perform a synchronous HTTP GET and print the result. _(needs a reachable server)_
- [`com/example/httpclient/requests/PostJsonDemo.cpp`](com/example/httpclient/requests/PostJsonDemo.cpp) — POST a JSON request body with a content-type header. _(needs a reachable server)_
- [`com/example/httpclient/requests/RedirectDemo.cpp`](com/example/httpclient/requests/RedirectDemo.cpp) — follow HTTP redirects automatically. _(needs a reachable server)_

### resilience

Automatic retries with backoff via retrypolicy.

- [`com/example/httpclient/resilience/RetryDemo.cpp`](com/example/httpclient/resilience/RetryDemo.cpp) — automatic retries with backoff via RetryPolicy. _(needs a reachable server)_
- [`com/example/httpclient/resilience/TimeoutDemo.cpp`](com/example/httpclient/resilience/TimeoutDemo.cpp) — configure timeouts and handle a timeout failure. _(needs a reachable server)_

### responses

Read what came back.

- [`com/example/httpclient/responses/GzipResponseDemo.cpp`](com/example/httpclient/responses/GzipResponseDemo.cpp) — request gzip and read the transparently decoded body. _(needs a reachable server)_

## APIs demonstrated

`CookieManager`, `CookiePolicy`, `CookieStore`, `Duration`, `HttpAuthenticator`, `HttpBody`, `HttpClient`, `HttpCredentialsAuthenticator`, `HttpRequest`, `HttpResponse`, `HttpTimeoutException`, `RedirectPolicy`, `RetryPolicy`, `URI`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), `http`, `http3`, [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`log`](../log/), [`net`](../net/), [`nio`](../nio/), `quic`, [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), [`xml`](../xml/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/httpclient/authentication/BasicAuthDemo.cpp` — needs a reachable server.
- `com/example/httpclient/caching/CacheDemo.cpp` — needs a reachable server.
- `com/example/httpclient/cookies/CookieDemo.cpp` — needs a reachable server.
- `com/example/httpclient/requests/GetDemo.cpp` — needs a reachable server.
- `com/example/httpclient/requests/PostJsonDemo.cpp` — needs a reachable server.
- `com/example/httpclient/requests/RedirectDemo.cpp` — needs a reachable server.
- `com/example/httpclient/resilience/RetryDemo.cpp` — needs a reachable server.
- `com/example/httpclient/resilience/TimeoutDemo.cpp` — needs a reachable server.
- `com/example/httpclient/responses/GzipResponseDemo.cpp` — needs a reachable server.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target HttpClientGetDemo
../build/httpclient/HttpClientGetDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/httpclient/HttpClientGetDemo` becomes `../build/httpclient/Release/HttpClientGetDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/httpclient/requests/GetDemo.cpp -o HttpClientGetDemo && ./HttpClientGetDemo
```
