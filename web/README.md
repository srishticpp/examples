# web examples

## Module purpose

Request, response and handler contracts for applications

## Required installation feature

Install the SDK with the `web` feature selected; these examples are then staged under `<version>/examples/web/`.

## Primary namespace

`com::srishticpp::web`

## Start here

[`com/example/web/HelloWebDemo.cpp`](com/example/web/HelloWebDemo.cpp) — register a typed controller route over the production server.

## Examples by capability

### web

Everything this module does; it is small enough to keep flat.

- [`com/example/web/WebApplicationFeaturesDemo.cpp`](com/example/web/WebApplicationFeaturesDemo.cpp) — explicit binding, validation, JSON, security, and extensions.
- [`com/example/web/WebAsyncStreamingDemo.cpp`](com/example/web/WebAsyncStreamingDemo.cpp) — Future-based handling and incremental file responses.
- [`com/example/web/HelloWebDemo.cpp`](com/example/web/HelloWebDemo.cpp) — register a typed controller route over the production server.

## APIs demonstrated

`BindingContext`, `BlockingAsyncWebHandlerAdapter`, `Charset`, `CompletableFuture`, `ExceptionMapperRegistry`, `File`, `FileInputStream`, `Files`, `HandlerInterceptor`, `HttpServer`, `Integer`, `JsonMessageWriter`, `JsonRequestBinder`, `ResponseEntity`, `ResponseEntityConverter`, `RouteRegistry`, `StreamingBody`, `ValidatedRequestBinder`, `WebApplication`, `WebRequest`, `WebResponseBuilder`

## Dependencies

These examples also use: [`auth`](../auth/), [`collection`](../collection/), [`concurrent`](../concurrent/), `http`, [`httpserver`](../httpserver/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`net`](../net/), [`observability`](../observability/), [`time`](../time/), [`unicode`](../unicode/), [`validate`](../validate/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target WebHelloDemo
../build/web/WebHelloDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/web/WebHelloDemo` becomes `../build/web/Release/WebHelloDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/web/HelloController.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/web com/example/web/HelloWebDemo.cpp com/example/web/HelloController.cpp -o WebHelloDemo && ./WebHelloDemo
```
