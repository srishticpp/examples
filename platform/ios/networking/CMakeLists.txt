# Srishti's HTTP client inside an iOS app.
# Configure one build directory per SDK -- see hello-srishti/CMakeLists.txt:
#
#   cmake -S . -B build-simulator -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphonesimulator -DSrishti_DIR=<root>/sdk/current/cmake
#   cmake --build build-simulator --config Debug
cmake_minimum_required(VERSION 3.28)

if(NOT DEFINED CMAKE_OSX_SYSROOT)
  message(FATAL_ERROR
    "Choose the SDK when configuring: -DCMAKE_OSX_SYSROOT=iphonesimulator or "
    "-DCMAKE_OSX_SYSROOT=iphoneos (with -DCMAKE_SYSTEM_NAME=iOS -G Xcode). "
    "Srishti selects its simulator or device libraries at configure time.")
endif()
set(CMAKE_OSX_DEPLOYMENT_TARGET "17.0" CACHE STRING "Minimum iOS version")

project(SrishtiNetworking LANGUAGES CXX OBJCXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  message(FATAL_ERROR "Configure with -DCMAKE_SYSTEM_NAME=iOS; this is an iOS application.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_STANDARD 20)
set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)

if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../cmake" ABSOLUTE)
endif()
# httpclient brings net, crypto and the bundled OpenSSL archives with it; the
# Security framework it uses for certificate trust comes with Srishti::lang's
# system libraries.
find_package(Srishti CONFIG REQUIRED COMPONENTS lang httpclient)

add_executable(SrishtiNetworking MACOSX_BUNDLE
  src/main.mm
  src/SRSResultsView.mm
  src/NetworkProbe.mm
  src/com/example/networking/PageProbe.cpp)

# Each C++ class sits in its Java package folder under src
# (com/example/networking/ is com::example::networking) and is included by that full path.
target_include_directories(SrishtiNetworking PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

set_target_properties(SrishtiNetworking PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "com.srishticpp.examples.networking"
  MACOSX_BUNDLE_BUNDLE_NAME "Srishti Networking"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.srishticpp.examples.networking"
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
  XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC "YES"
  XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic")
target_compile_options(SrishtiNetworking PRIVATE $<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>)
target_link_libraries(SrishtiNetworking PRIVATE Srishti::httpclient Srishti::lang "-framework UIKit")
