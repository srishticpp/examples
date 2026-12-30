# Srishti UI on iOS: the smallest application, written as a desktop one is --
# SRISHTI_MAIN and Application::run() -- with no Objective-C of its own. The
# ui backend supplies the application delegate and the scene delegate; this
# project supplies the bundle and its Info.plist.
#
# One build directory per SDK. The Srishti package config picks the device
# libraries (ios/lib) or the simulator libraries (ios-simulator/lib) when CMake
# CONFIGURES, from CMAKE_OSX_SYSROOT:
#
#   cmake -S . -B build-simulator -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphonesimulator -DSrishti_DIR=<root>/sdk/current/cmake
#   cmake --build build-simulator --config Debug
#
#   cmake -S . -B build-device -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphoneos -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<team id> \
#     -DSrishti_DIR=<root>/sdk/current/cmake
#   open build-device/SrishtiUiHello.xcodeproj
cmake_minimum_required(VERSION 3.28)

if(NOT DEFINED CMAKE_OSX_SYSROOT)
  message(FATAL_ERROR
    "Choose the SDK when configuring: -DCMAKE_OSX_SYSROOT=iphonesimulator or "
    "-DCMAKE_OSX_SYSROOT=iphoneos (with -DCMAKE_SYSTEM_NAME=iOS -G Xcode). "
    "Srishti selects its simulator or device libraries at configure time.")
endif()
# The deployment floor the Srishti iOS libraries are built for.
set(CMAKE_OSX_DEPLOYMENT_TARGET "17.0" CACHE STRING "Minimum iOS version")

project(SrishtiUiHello LANGUAGES CXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  message(FATAL_ERROR "Configure with -DCMAKE_SYSTEM_NAME=iOS; this is an iOS application.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Without -DSrishti_DIR, use the SDK this example is installed in:
# <version>/examples/platform/ios/ui-hello.
if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../cmake" ABSOLUTE)
endif()
find_package(Srishti CONFIG REQUIRED COMPONENTS ui)

add_executable(SrishtiUiHello MACOSX_BUNDLE src/com/example/uihello/UiHello.cpp)

# Each C++ class sits in its Java package folder under src
# (com/example/uihello/ is com::example::uihello) and is included by that full path.
target_include_directories(SrishtiUiHello PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

set_target_properties(SrishtiUiHello PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "com.srishticpp.examples.uihello"
  MACOSX_BUNDLE_BUNDLE_NAME "Srishti UI"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.srishticpp.examples.uihello"
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
  XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic")

# Srishti::ui carries the include directory, every archive ui needs in link
# order, and the system frameworks behind them: UIKit, QuartzCore and Metal
# among them, so the application names none itself.
target_link_libraries(SrishtiUiHello PRIVATE Srishti::ui)
