# templates examples

## Module purpose

Server-side templates with context-aware escaping

## Required installation feature

Install the SDK with the `templates` feature selected; these examples are then staged under `<version>/examples/templates/`.

## Primary namespace

`com::srishticpp::templates`

## Start here

[`com/example/templates/TemplatesEmailRenderingDemo.cpp`](com/example/templates/TemplatesEmailRenderingDemo.cpp) — render a subject, a text body, and an HTML body from one.

## Examples by capability

### templates

Everything this module does; it is small enough to keep flat.

- [`com/example/templates/TemplatesEmailRenderingDemo.cpp`](com/example/templates/TemplatesEmailRenderingDemo.cpp) — render a subject, a text body, and an HTML body from one.
- [`com/example/templates/TemplatesHtmlPageDemo.cpp`](com/example/templates/TemplatesHtmlPageDemo.cpp) — render an HTML page, with escaping decided by context.
- [`com/example/templates/TemplatesLayoutRenderingDemo.cpp`](com/example/templates/TemplatesLayoutRenderingDemo.cpp) — a base layout, header and footer fragments, a content.

## APIs demonstrated

`MemoryTemplateLoader`, `TemplateEngine`, `TemplateSecurityException`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TemplatesEmailRenderingDemo
../build/templates/TemplatesEmailRenderingDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/templates/TemplatesEmailRenderingDemo` becomes `../build/templates/Release/TemplatesEmailRenderingDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/templates/TemplatesEmailRenderingDemo.cpp -o TemplatesEmailRenderingDemo && ./TemplatesEmailRenderingDemo
```
