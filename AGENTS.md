# Using the SrishtiCpp SDK examples

You are building an application against an installed SrishtiCpp SDK. This
directory is the worked-example half of the SDK; the installed headers and the
documentation under `<SDK>/docs/` are the other half. Use them together, and
treat the installed headers and API reference as authoritative where an
example and the documentation disagree.

## How to find the example you need

1. **Identify the module.** The module name is the segment after
   `com/srishticpp/` in an include path, and the suffix of the library in a
   linker error.

   | You saw | The module is |
   | --- | --- |
   | `#include "com/srishticpp/concurrent/CompletableFuture.hpp"` | `concurrent` |
   | `#include "com/srishticpp/http/client/HttpClient.hpp"` | `httpclient` |
   | `undefined symbols ... srishticppjson` | `json` |

   A few package paths differ from their module name: `com/srishticpp/http/client/`
   is the `httpclient` module, `com/srishticpp/security/` is part of `crypto`, and
   `com/srishticpp/sdbc/postgres/` is `postgres`. `index.json` records the
   `namespace` of every module, so search it when the mapping is not obvious.

2. **Open `index.json`** and find that module. One entry per module: its
   `summary`, `namespace`, `startHere` example, capability names and package
   list. Every public module's directory is installed with the SDK; the
   `installFeature` field names the development installer's component and
   carries no meaning here.

3. **Read `<module>/README.md`.** It answers: what the module does, which
   example to read first, which class solves which problem, which examples are
   deterministic, and which need credentials or a live service.

4. **Start with the file named by `startHere`.** It is the shortest complete
   program that uses the module correctly.

5. **Then read the capability you need.** `<module>/module.json` lists every
   example with a title and the exact public types it demonstrates, grouped by
   capability. Search its `apis` arrays when you know the class name but not
   which example uses it.

6. **Check the flags before copying.** Each example records
   `requiresNetwork`, `requiresCredentials`, `requiresUser` (it waits for a
   person at the machine) and any `environment` variables it reads. An example
   with `requiresCredentials: true` will not run in a sandbox without
   configuration.

7. **Follow `relatedModules` only when you need to.** It lists the modules this
   one is normally used with, so you can find the adjacent example instead of
   guessing an API.

The same files are reachable through the SDK's MCP server: `get_srishti_example`
answers with an example's source and metadata, and the resource
`srishti-api://example/<module>/<file>` reads one file as written. A shell gets
the same answer from `srishti-mcpserver example --module <module>`.

## What these examples are, and are not

- They demonstrate **public API usage**. Everything they call is available to
  any application that installed the SDK.
- They are **not framework internals**, and not a specification. Where an
  example and the API documentation disagree, the **installed headers and API
  documentation are authoritative**.
- They favour clarity over completeness. Production concerns an example may
  omit: exhaustive error reporting, configuration loading, retry and timeout
  tuning, observability, and shutdown ordering under load.
- **No example uses a private header.** If you find yourself reaching for a
  header under an `internal/` path, the example is not showing you that; look
  for the public entry point instead.

## Conventions every example follows

Copy these; they are the framework's house style, not incidental.

- **Entry point.** A class with `static void main(const Array<String>& args)`,
  registered with the `SRISHTI_MAIN` macro.

  ```cpp
  #include "com/srishticpp/lang/Main.hpp"

  using namespace com::srishticpp::lang;

  class ThingDemo {
  public:
     static void main(sunused const Array<String>& args) {
        System::out.println("hello"_s);
     }
  };

  SRISHTI_MAIN(ThingDemo)
  ```

  Mark the parameter `sunused` when the program ignores its arguments. The
  macro converts `argv`, applies `-Dkey=value` as system properties, catches
  any uncaught `Throwable`, and exits 0 on success or 1 on failure. To exit
  with another status, call `System::exit(code)`. A program that must keep its
  own `int main` calls `Main::args` instead; the "Existing Projects" guide in
  the installed documentation shows how.

- **Types.** Srishti types throughout: `String`, `Array<T>`, `ArrayList<T>`,
  `sint`/`sdouble`/`sbool`, `SafePointer<T>`, `Optional<T>`. No `std::`
  containers, no raw `new`/`delete`, no native streams in example code. An
  application that already has standard-library code keeps it and converts at
  the boundary; the examples show the framework side of that boundary.

- **Literals.** `"text"_s` for a `String`, `42_si` for `sint`, `1.5_sd` for
  `sdouble`, `10_sl` for `slong`.

- **Namespaces.** One `using namespace com::srishticpp::<package>;` per package,
  rather than a list of per-symbol `using` declarations.

- **Null.** `null` and `snull`, not `nullptr`.

- **Layout.** `<module>/<capability>/<Concept>Demo.cpp`. Small modules keep
  their examples flat in `<module>/`.

## Building and running

Every example builds against the *installed* SDK, which is a separate download. Set `SRISHTI_SDK` to
the `root` that `srishti sdk info` prints, then, from this directory:

```sh
export SRISHTI_SDK="<root>"
cmake -S . -B build
cmake --build build --target LangHelloDemo
./build/lang/LangHelloDemo
```

A single example also compiles standalone with the bundled `srishtic` driver,
which injects the SDK's include and link flags:

```sh
srishtic lang/com/example/lang/basics/HelloDemo.cpp -o HelloDemo && ./HelloDemo
```

A few examples need more than their own file: an examples-only header, a shared
support translation unit, or both. `module.json` records them per example as
`supportSources` and `includeDirs`, and the module's `README.md` spells the
command out; do not guess at the extras.

`./run-smoke.sh` compiles every example and runs the deterministic ones;
`./run-smoke.sh --sdk-linkage shared` does the same against the SDK's shared
libraries. Run it from a scratch directory of your own.

## Building for Android or iOS

The module examples are written for a desktop console, but the APIs they use
are the same on Android and iOS, except the desktop-only `ui` module. When the
task is to put SrishtiCpp *into* a mobile app, read `platform/android/README.md`
(installed with the Android add-on) or `platform/ios/README.md` (installed with
the macOS SDK's iOS targets) first. Each lists what an app must do that a
desktop program does not: set the temp and home directories on Android, keep
C++ exceptions out of JNI, Objective-C and Swift frames, convert text correctly
at the boundary, keep blocking calls off the main thread, redirect
`System::out`, and choose the simulator or device libraries when configuring.
Then copy the example that matches: `hello-srishti/` for the build, the others
for one concern each.

## If an example does not exist for what you need

The examples cover, per module: getting started, the normal application
workflow, configuration, error handling, resource ownership and shutdown,
security-sensitive behaviour where it applies, and one realistic integration.
They deliberately do **not** cover every class.

When there is no example for the class you need, read the installed header for
that class. It carries the contract, the parameter and exception documentation,
and usually a usage snippet. Prefer that over inferring behaviour from a
neighbouring example, and ask the SDK's `search_srishti_api` and
`inspect_srishti_symbol` tools, or `srishti-search`, before writing code.

## Files in this directory

| File | Purpose |
| --- | --- |
| `index.json` | Generated map of every installed module. Start here. Never edit by hand. |
| `AGENTS.md` | This file. |
| `README.md` | The same map, for people. |
| `CMakeLists.txt` | Builds every example against the installed SDK. |
| `run-smoke.sh` | Compiles every example and runs the deterministic ones. |
| `<module>/README.md` | What the module does and which example to read. |
| `<module>/module.json` | Machine-readable example metadata for the module. |
| `platform/android/`, `platform/ios/` | Android and iOS applications that embed SrishtiCpp. Present when the Android add-on or an iOS target is installed. Not in `index.json`: each platform's README is its index. |
