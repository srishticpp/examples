# Srishti on Android — integration examples

Use the SDK root reported by `srishti sdk info` for `SRISHTI_SDK` in the
commands below; select the intended All Users, Just Me or custom installation.
On macOS/Linux, export that value in the terminal before running the examples.

Six small Android applications that show how Srishti C++ runs **inside a real
Android app**: the Gradle and NDK build, the JNI boundary, APK assets, the app
sandbox, networking and threads, and a Srishti UI application.

They teach integration, not the Srishti API. Strings, collections, JSON, crypto
and the rest work on Android exactly as in the per-module examples one level
up (`examples/<module>/`), so none of that is repeated here. Each app keeps
its Srishti code in plain C++ classes, which are the same on every platform, and
puts only the Android-specific code in a thin JNI layer.

Under `src/main/cpp/`, each C++ class sits in its Java package folder, as the
per-module examples do: `hello-srishti/src/main/cpp/com/example/hello/Greeting.hpp`
declares `com::example::hello::Greeting`, and is included by that full path
(`#include "com/example/hello/Greeting.hpp"`), with `src/main/cpp` as the include
directory. The JNI glue (`*_jni.cpp`, whose exported `Java_...` names follow the
Java classes) and `CMakeLists.txt` stay at the root of `src/main/cpp/`.

| Example | What it shows |
| --- | --- |
| [`hello-srishti/`](hello-srishti/) | **Start here.** Building and linking Srishti with Gradle, CMake and the NDK. Selecting ABIs. One JNI call. 16 KB page alignment. |
| [`filesystem/`](filesystem/) | The Android-specific setup Srishti needs: pointing its home and temp directories at the app's private storage from `Application.onCreate`. Then persistent, cache and temporary files through `Files`. |
| [`assets/`](assets/) | Files packaged under `src/main/assets`. They are inside the APK and have no path, so the example reads them with `AAssetManager`, or extracts them once for APIs that need a `File`. |
| [`networking/`](networking/) | An HTTPS request with `HttpClient` on a worker thread. The `INTERNET` permission. Where TLS trust comes from, and which Java network settings do *not* apply to native sockets. |
| [`native-integration/`](native-integration/) | `JNI_OnLoad` and `RegisterNatives`. Exact UTF-16 text conversion. Srishti exceptions mapped to Java exception types. Callbacks into Java from a Srishti `Thread` (attach/detach). `System::out` routed to logcat. The crash handler. |
| [`ui-hello/`](ui-hello/) | A **Srishti UI** application with no Java or JNI of its own: `main()` and `Application::run()` as on a desktop. The manifest declares the SDK's `SrishtiActivity` with the library's name, and Gradle depends on the add-on's precompiled `android/aar/srishti-ui.aar`. The lifecycle, system-bar and keyboard insets, and a dialog in the one window that Back closes. |
| [`richtext-editor/`](richtext-editor/) | The SDK's **Rich Text Editor**, the desktop example unchanged, as an Android app: the same sources (shipped here in `editor/`) built into the library `SrishtiActivity` loads, and a launcher icon of vector drawables, with no bitmap at any density. Page view with pinch zoom, the finger's edit bar, TalkBack, Speak and Spell, and a toolbar that folds into More in landscape. |

Every app but `ui-hello` and `richtext-editor`, which draw themselves with Srishti UI, shows its results
the same way. The Srishti code returns one string
per row -- `"<kind>\t<label>\t<value>"`, where the kind is `section`, `row`,
`ok`, `fail` or `note` -- and `ResultsScreen.java` turns those into a titled
card of labelled rows. So the C++ stays about Srishti, the Java stays about
Android, and each example still shows a Java `String[]` crossing the JNI
boundary.

## Requirements

- **The Srishti SDK and its Android add-on, same version.** First install the
  SDK for your macOS, Linux or Windows machine. Then install
  `srishti-sdk-<version>-android-addon.zip` on top of it with its `install.sh`
  or `install.cmd`. This directory is part of that add-on:
  `<root>/sdk/versions/<MAJOR.MINOR>/examples/platform/android/`.
- **Android NDK 27.0.12077973**, the NDK the add-on's archives are built with.
- **CMake 3.22.1** from the Android SDK Manager, or any newer CMake.
- **Android Gradle Plugin 9.2.0** with Gradle 9.4.1 or newer, and JDK 17.
- **The `httpclient` module for `networking/`, and `ui` for `ui-hello/` and `richtext-editor/`.** The
  others need only Core. An
  add-on built without a module leaves its example out rather than shipping one
  that cannot configure.
- **An activated Srishti developer licence.** `find_package(Srishti)` checks it
  when CMake configures, using the host SDK's `bin/srishti`. The app itself never
  checks a licence at run time.

Supported ABIs are the ones the add-on ships: **arm64-v8a**, **armeabi-v7a**
and **x86_64**. The minimum API level is **24**. Each example's `build.gradle`
sets `abiFilters` to all three; remove the ones you do not need.

## Building and running

Open any example directory in Android Studio, or build it from a terminal. No
Gradle wrapper is included; run `gradle wrapper` once in a directory to add one.

```sh
cd hello-srishti
gradle assembleDebug                                # uses the SDK this directory is installed in
adb install -r build/outputs/apk/debug/*.apk
adb shell am start -n com.srishticpp.examples.hello/.MainActivity
adb logcat -s HelloSrishti
```

### Static or shared Srishti

Each project links whatever the installed add-on carries: the Srishti archives
(`android/lib/<abi>/libsrishticpp*.a`) when it has them, else its shared
libraries (`android/lib/<abi>/shared/`). The public SDK's add-on ships shared
libraries only, so there it defaults to shared. `-Psrishti.linkage=static` or
`shared` chooses explicitly, and a linkage the add-on cannot satisfy stops the
build with a message naming the other:

```sh
gradle assembleDebug -Psrishti.linkage=shared
```

Static linkage puts the archives into the app's own library, and the APK
carries nothing else. Shared linkage also selects the `c++_shared` C++ runtime, which the shared libraries
require: two copies of libc++ in one process do not recognize each other's
exceptions. The build copies the libraries the app actually links -- and only
those -- into the APK beside its own, so `hello-srishti` grows by
`libsrishticpplang.so` and the runtime, while `networking/` carries the HTTP
and TLS stack as well. A debug APK keeps the libraries' symbols, so expect it
to be large.

Each example is **self-contained**. Copy a directory anywhere and it builds on
its own. Out of its installed place, tell it where the SDK is. Use whichever
of these suits you:

- `"-Psrishti.sdk.dir=$SRISHTI_SDK"` on the command line
- `srishti.sdk.dir=...` in `gradle.properties`
- the `SRISHTI_SDK_DIR` environment variable

## What every Android app using Srishti needs to know

- **Link into your own `.so`.** Each example builds one shared library and
  links Srishti into it with `Srishti::<module>` targets, from the archives or
  the shared libraries as described above. `find_package` finds the SDK through
  `-DSrishti_DIR=<sdk>/cmake`, not `CMAKE_PREFIX_PATH`, because the NDK toolchain
  ignores prefixes outside its sysroot. With the shared libraries the whole app
  must use `-DANDROID_STL=c++_shared`; see `android/README.md` in the SDK.
- **No initialization call is required.** Nothing needs registering in
  `JNI_OnLoad`. Time-zone, Unicode and CLDR data are compiled into the
  libraries, so there are no data files to stage.
- **Set the home and temp directories yourself.** An app process has no
  `HOME` or `TMPDIR`, and cannot write `/tmp`. Until you set them,
  temporary-file APIs fail. See `filesystem/src/main/cpp/com/example/sandbox/AppDirectories.cpp`.
- **`System::out` prints nowhere.** An app's stdout and stderr go to
  `/dev/null`. Redirect them with `System::setOut` / `System::setErr`, for
  example to logcat as in
  `native-integration/src/main/cpp/com/example/integration/LogcatOutput.cpp`.
- **Never let a C++ exception reach the JVM.** Catch everything in every JNI
  function and raise a Java exception instead.
- **JNI's `GetStringUTFChars` and `NewStringUTF` are not UTF-8.** They use
  modified UTF-8, which mangles characters outside the Basic Multilingual
  Plane, such as emoji. Convert through UTF-16 instead, as every example's
  `toJava`/`fromJava` helpers do
  (`native-integration/src/main/cpp/com/example/integration/JniBridge.cpp`
  explains it).
- **Keep blocking work off the main thread.** Srishti's `HttpClient` blocks the
  thread that calls it. Android does not stop native code from doing that; the
  app freezes and is reported as not responding.
- **HTTPS uses the system CA store.** Public sites work with no bundled
  certificates. `network_security_config.xml`, certificate pinning configured
  there, and user-installed CAs affect Java networking only. Configure trust in
  code instead (`SSLParameters`).
- **Srishti's crash handler installs itself.** On SIGSEGV, SIGABRT and similar
  signals it logs the native stack, also to logcat, then exits. If the app
  uses its own native crash reporter, call
  `Runtime::getRuntime().disableCrashStackTrace()` early.
- **Some APIs cannot work on Android.** `ProcessBuilder::start` throws: apps
  cannot launch arbitrary child processes. `os.name` is `"Linux"`, and `os.arch`
  is the kernel's architecture, not the ABI your library was built for.
- **Align for 16 KB pages.** Android 15 devices can use a 16 KB page size, and
  Google Play requires native libraries to load on them. With NDK 27, link the
  app's `.so` with `-Wl,-z,max-page-size=16384`, as every example does.
