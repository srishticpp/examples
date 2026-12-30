# The app's native library: Srishti UI linked into one .so that holds the
# application's main(). SrishtiActivity loads it -- the manifest names it in
# com.srishticpp.ui.lib_name -- and runs main() on a UI thread of its own.
#
# Gradle runs this with the NDK toolchain once per ABI in abiFilters and passes
# -DSrishti_DIR. It also configures on its own, which is how the SDK's packaging
# check builds it:
#
#   cmake -S src/main/cpp -B build-arm64 -G Ninja \
#     -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_ROOT/build/cmake/android.toolchain.cmake \
#     -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-30 \
#     -DSrishti_DIR=<root>/sdk/current/cmake
cmake_minimum_required(VERSION 3.22.1)
project(ui_hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Without -DSrishti_DIR, use the SDK this example is installed in:
# <version>/examples/platform/android/ui-hello/src/main/cpp.
if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../../../../cmake" ABSOLUTE)
endif()

# The unified config sees CMAKE_SYSTEM_NAME=Android and selects
# android/lib/${ANDROID_ABI}. It also runs the host SDK's bin/srishti to check
# the developer licence -- at build time only; the app never checks one.
find_package(Srishti CONFIG REQUIRED COMPONENTS ui)

add_library(uihello SHARED com/example/uihello/UiHello.cpp)

# Each C++ class sits in its Java package folder under src/main/cpp
# (com/example/uihello/ is com::example::uihello) and is included by that full path.
target_include_directories(uihello PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

# Srishti::ui carries the include directory, every archive ui needs in link
# order and the NDK libraries behind them (android, jnigraphics, EGL, GLESv2,
# log). The
# activity's native methods are in the ui archive and reach this library with
# it, beside main(), which SrishtiActivity looks up by name.
target_link_libraries(uihello PRIVATE Srishti::ui)

# Android 15 devices can run a 16 KB page-size kernel, and Google Play requires
# native libraries to load there. NDK 27 still defaults to 4 KB alignment for
# the app's own .so; the Srishti archives are compiled for either.
target_link_options(uihello PRIVATE "-Wl,-z,max-page-size=16384")

# With -DSRISHTI_LINKAGE=shared the app links the SDK's shared libraries, which
# then have to travel in the APK. SRISHTI_LIBS holds what this app actually
# uses -- shared linkage records only that -- so only those are copied, into the
# per-ABI directory the Gradle build packages from.
if(SRISHTI_LINKAGE STREQUAL "shared" AND DEFINED SRISHTI_JNILIBS_DIR)
  add_custom_command(TARGET uihello POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}")
  foreach(_srishti_library IN LISTS SRISHTI_LIBS)
    if(_srishti_library MATCHES "\\.so$")
      add_custom_command(TARGET uihello POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_srishti_library}" "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}/")
    endif()
  endforeach()
endif()
