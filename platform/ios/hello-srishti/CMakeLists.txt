# Hello Srishti for iOS: the smallest UIKit application that runs Srishti C++.
#
# One build directory per SDK. The Srishti package config picks the device
# libraries (ios/lib) or the simulator libraries (ios-simulator/lib) when CMake
# CONFIGURES, from CMAKE_OSX_SYSROOT, so a project configured for one cannot
# be built for the other by switching the destination in Xcode:
#
#   cmake -S . -B build-simulator -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphonesimulator -DSrishti_DIR=<root>/sdk/current/cmake
#   cmake --build build-simulator --config Debug
#
#   cmake -S . -B build-device -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphoneos -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<team id> \
#     -DSrishti_DIR=<root>/sdk/current/cmake
#   open build-device/HelloSrishti.xcodeproj
cmake_minimum_required(VERSION 3.28)

if(NOT DEFINED CMAKE_OSX_SYSROOT)
  message(FATAL_ERROR
    "Choose the SDK when configuring: -DCMAKE_OSX_SYSROOT=iphonesimulator or "
    "-DCMAKE_OSX_SYSROOT=iphoneos (with -DCMAKE_SYSTEM_NAME=iOS -G Xcode). "
    "Srishti selects its simulator or device libraries at configure time.")
endif()
# The deployment floor the Srishti iOS libraries are built for.
set(CMAKE_OSX_DEPLOYMENT_TARGET "17.0" CACHE STRING "Minimum iOS version")

project(HelloSrishti LANGUAGES CXX OBJCXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  message(FATAL_ERROR "Configure with -DCMAKE_SYSTEM_NAME=iOS; this is an iOS application.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_STANDARD 20)
set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)

# Without -DSrishti_DIR, use the SDK this example is installed in:
# <version>/examples/platform/ios/hello-srishti.
if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../cmake" ABSOLUTE)
endif()
# The unified config sees CMAKE_SYSTEM_NAME=iOS and selects ios/ or
# ios-simulator/ from the sysroot. It runs the host SDK's bin/srishti to check
# the developer licence -- at build time only; the app never checks one.
find_package(Srishti CONFIG REQUIRED COMPONENTS lang)

add_executable(HelloSrishti MACOSX_BUNDLE
  src/main.mm
  src/SRSResultsView.mm
  src/com/example/hello/Greeting.cpp)

# Each C++ class sits in its Java package folder under src
# (com/example/hello/ is com::example::hello) and is included by that full path.
target_include_directories(HelloSrishti PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

set_target_properties(HelloSrishti PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "com.srishticpp.examples.hello"
  MACOSX_BUNDLE_BUNDLE_NAME "Hello Srishti"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.srishticpp.examples.hello"
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
  XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC "YES"
  XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic")
target_compile_options(HelloSrishti PRIVATE $<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>)

# Srishti::lang carries the include directory, the archives and the system
# frameworks they need (CoreFoundation, Foundation, Security). UIKit is the
# app's own dependency.
target_link_libraries(HelloSrishti PRIVATE Srishti::lang "-framework UIKit")
