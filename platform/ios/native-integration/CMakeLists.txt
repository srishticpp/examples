# A Swift iOS app calling Srishti C++ through an Objective-C++ bridge.
# Configure one build directory per SDK -- see hello-srishti/CMakeLists.txt:
#
#   cmake -S . -B build-simulator -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphonesimulator -DSrishti_DIR=<root>/sdk/current/cmake
#   cmake --build build-simulator --config Debug
#
# The Xcode generator is the supported one here: it compiles the Swift and
# Objective-C++ halves against each other through the bridging header.
cmake_minimum_required(VERSION 3.28)

if(NOT DEFINED CMAKE_OSX_SYSROOT)
  message(FATAL_ERROR
    "Choose the SDK when configuring: -DCMAKE_OSX_SYSROOT=iphonesimulator or "
    "-DCMAKE_OSX_SYSROOT=iphoneos (with -DCMAKE_SYSTEM_NAME=iOS -G Xcode). "
    "Srishti selects its simulator or device libraries at configure time.")
endif()
set(CMAKE_OSX_DEPLOYMENT_TARGET "17.0" CACHE STRING "Minimum iOS version")

project(SrishtiNativeIntegration LANGUAGES CXX OBJCXX Swift)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  message(FATAL_ERROR "Configure with -DCMAKE_SYSTEM_NAME=iOS; this is an iOS application.")
endif()
if(NOT CMAKE_GENERATOR STREQUAL "Xcode")
  message(FATAL_ERROR "Configure with -G Xcode: the Swift bridging header needs it.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_STANDARD 20)
set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
set(CMAKE_Swift_LANGUAGE_VERSION 5)

if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../cmake" ABSOLUTE)
endif()
find_package(Srishti CONFIG REQUIRED COMPONENTS lang)

add_executable(SrishtiNativeIntegration MACOSX_BUNDLE
  src/AppDelegate.swift
  src/SRSResultsView.mm
  src/SRSTextTools.mm
  src/com/example/integration/TextService.cpp
  src/com/example/integration/UnifiedLogOutput.cpp)

# Each C++ class sits in its Java package folder under src
# (com/example/integration/ is com::example::integration) and is included by that full path.
target_include_directories(SrishtiNativeIntegration PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

set_target_properties(SrishtiNativeIntegration PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "com.srishticpp.examples.nativeintegration"
  MACOSX_BUNDLE_BUNDLE_NAME "Srishti Swift"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.srishticpp.examples.nativeintegration"
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
  XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC "YES"
  XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"
  # Swift sees SRSTextTools.h through this header, and only through it.
  XCODE_ATTRIBUTE_SWIFT_OBJC_BRIDGING_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/BridgingHeader.h")
target_compile_options(SrishtiNativeIntegration PRIVATE $<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>)
target_link_libraries(SrishtiNativeIntegration PRIVATE Srishti::lang "-framework UIKit")
