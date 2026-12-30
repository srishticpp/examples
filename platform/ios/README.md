# Srishti on iOS — integration examples

Use the SDK root reported by `srishti sdk info` for `SRISHTI_SDK` in the
commands below; select the intended All Users, Just Me or custom installation.
On macOS/Linux, export that value in the terminal before running the examples.

Six small iOS applications that show how Srishti C++ runs **inside a real iOS
app**: the CMake/Xcode build, device and simulator libraries, the
Objective-C++ bridge, Swift, the app bundle, the sandbox, networking and
threads, and a Srishti UI application.

They teach integration, not the Srishti API. Strings, collections, JSON, crypto
and the rest work on iOS exactly as in the per-module examples one level up
(`examples/<module>/`), so none of that is repeated here. Each app keeps its
Srishti code in plain C++ classes, which are the same on every platform, and
puts only the Apple-specific code in `.mm` files.

Under `src/`, each C++ class sits in its Java package folder, as the per-module
examples do: `hello-srishti/src/com/example/hello/Greeting.hpp` declares
`com::example::hello::Greeting`, and is included by that full path
(`#include "com/example/hello/Greeting.hpp"`), with `src` as the include
directory. The Objective-C and Objective-C++ files (`main.mm`, the `SRS*`
classes, the bridging header), which have no namespaces, stay at the root of
`src/`.

| Example | What it shows |
| --- | --- |
| [`hello-srishti/`](hello-srishti/) | **Start here.** Building and linking Srishti into a UIKit app with CMake and Xcode. Separate device and simulator builds. The scene life cycle. Calling C++ from Objective-C++. |
| [`bundle/`](bundle/) | Shipping files inside the app bundle (`MACOSX_PACKAGE_LOCATION`), finding them with `NSBundle`, and reading them with Srishti's `File` and `Files`. |
| [`filesystem/`](filesystem/) | The sandbox's Application Support, Caches and tmp directories from Srishti. What each is for. Setting a Foundation attribute (exclude from backup) on a file Srishti wrote. |
| [`networking/`](networking/) | An HTTPS request with `HttpClient` on a GCD queue, with the rows delivered on the main queue, whether the request succeeded or failed. Where TLS trust comes from. |
| [`native-integration/`](native-integration/) | A **Swift** app calling Srishti through a C++-free Objective-C header and a bridging header. Srishti exceptions become Swift errors. Callbacks from a Srishti `Thread` arrive on the main queue. `System::out` goes to the unified log. The crash handler. |
| [`ui-hello/`](ui-hello/) | A **Srishti UI** application with no Objective-C of its own: `main()` and `Application::run()` as on a desktop, inside UIKit's scene life cycle. The `Info.plist` scene manifest. The lifecycle, safe-area and keyboard insets, and a dialog drawn inside the one window. |
| [`richtext-editor/`](richtext-editor/) | The SDK's **Rich Text Editor**, the desktop example unchanged, as an iPhone and iPad app: the same sources (shipped here in `editor/`), its own `Info.plist` and an asset-catalog icon. Page view with pinch zoom, the finger's edit bar, VoiceOver, Speak and Spell, and a toolbar that folds into More in landscape. A device build takes your team and a bundle identifier of your own: `-DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<team id> -DRICHTEXT_BUNDLE_ID=<id>`. |

Every app but `ui-hello` and `richtext-editor`, which draw themselves with Srishti UI, shows its results
the same way. The Srishti code returns one string
per row -- `"<kind>\t<label>\t<value>"`, where the kind is `section`, `row`,
`ok`, `fail` or `note` -- and `SRSResultsView` turns those into a titled card
of labelled rows. So the C++ stays about Srishti, the Objective-C++ stays about
UIKit, and each example still shows an `NSArray` of Srishti strings crossing
the bridge.

## Requirements

- **The Srishti SDK for macOS with the iOS and/or iOS Simulator targets
  selected.** This directory is installed with them, at
  `<SDK>/examples/platform/ios/`.
- **Xcode** (a stable release) with the iOS SDK, and **CMake 3.28** or newer.
- **The HTTP Client module for `networking/`, and UI for `ui-hello/` and
  `richtext-editor/`.** The others need only Core, so each of those is installed
  only when its module is selected too.
- **An activated Srishti developer licence.** `find_package(Srishti)` checks it
  when CMake configures, using the SDK's `bin/srishti`. The app itself never
  checks a licence at run time.

Architectures are the ones the SDK ships:

| Target | Libraries | Architectures |
| --- | --- | --- |
| iOS devices | `ios/lib/` | arm64 |
| iOS Simulator | `ios-simulator/lib/` | arm64, x86_64 |

The minimum deployment target is **iOS 17.0**.

## Building and running

Configure **one build directory per SDK**. The Srishti package config chooses
between device and simulator libraries when CMake configures, based on
`CMAKE_OSX_SYSROOT`. So a project configured for one cannot be built for the
other by changing the destination in Xcode. That fails to link, for example
with "building for 'iOS-simulator', but linking in object file ... built for
'iOS'".

```sh
cd hello-srishti

# Simulator: no signing needed.
cmake -S . -B build-simulator -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphonesimulator
cmake --build build-simulator --config Debug
xcrun simctl boot "iPhone 17"          # any available simulator
xcrun simctl install booted build-simulator/Debug-iphonesimulator/HelloSrishti.app
xcrun simctl launch booted com.srishticpp.examples.hello

# Device: sign with your team, then run from Xcode.
cmake -S . -B build-device -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<your team id>
open build-device/HelloSrishti.xcodeproj
```

Each example is **self-contained**. Copy a directory anywhere and it builds on
its own. Out of its installed place, add
`"-DSrishti_DIR=$SRISHTI_SDK/cmake"`.

## What every iOS app using Srishti needs to know

- **Link the static libraries into the app.** Link `Srishti::<module>` targets.
  They carry the include directory, the archives and the system frameworks
  Srishti needs: CoreFoundation, Foundation and Security. Add UIKit yourself.
  iOS has no shared Srishti libraries, and `System::loadLibrary` always returns
  false there.
- **No initialization call is required.** The sandbox provides `HOME` and
  `TMPDIR`, which Srishti reads, so `user.home`, `tmp.dir` and temporary files
  work with no setup. Time-zone, Unicode and CLDR data are compiled into the
  libraries, so there are no data files to add to the bundle.
- **Ask Foundation for directories.** Use `NSFileManager` or `NSBundle` to find
  Documents, Application Support, Caches and bundle resources, then hand the
  paths to Srishti. Store paths relative to those directories: the container
  path changes when the app is reinstalled or updated.
- **Objective-C++ at the boundary, plain C++ behind it.** A `.mm` file can
  include Srishti headers directly. Swift cannot. Give Swift an Objective-C
  header with no C++ in it, as `native-integration/SRSTextTools.h` does. In
  `.mm` files, name Srishti types individually rather than with
  `using namespace com::srishticpp::lang`, because Srishti's `Class` collides
  with Objective-C's `Class`.
- **Never let a C++ exception unwind through Objective-C, Swift, UIKit or GCD
  frames.** Catch in the bridge, and return an `NSError` or a value.
- **Text is exact.** `NSString`'s `UTF8String` and `stringWithUTF8String:` are
  real UTF-8, the same encoding as Srishti's `String`.
- **Keep blocking work off the main thread.** `HttpClient` blocks its calling
  thread. Run it on a background queue and update UIKit on the main queue.
- **HTTPS uses the system trust store.** An iOS app has no CA bundle file.
  When OpenSSL cannot find a certificate's issuer, Srishti asks the Security
  framework to evaluate the server's chain. Configure private roots in code
  with `SSLParameters`. App Transport Security settings in `Info.plist` govern
  `URLSession`, not Srishti's sockets. Connecting to a host on the local network
  still triggers the Local Network permission prompt, so add
  `NSLocalNetworkUsageDescription` if you do.
- **`System::out` is not visible outside the debugger.** Redirect it with
  `System::setOut`, for example to the unified log as in
  `native-integration/src/com/example/integration/UnifiedLogOutput.cpp`.
- **Srishti's crash handler installs itself.** On fatal signals it prints the
  native stack, then exits. If the app uses a crash reporter, call
  `Runtime::getRuntime().disableCrashStackTrace()` early.
- **Some APIs cannot work on iOS.** `ProcessBuilder::start` throws, because apps
  cannot launch child processes. `os.version` is the Darwin kernel release, not
  the iOS version; ask `UIDevice` for that.
