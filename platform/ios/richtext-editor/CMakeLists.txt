# The Rich Text Editor on iOS: the desktop example's own sources
# (examples/ui/richtext/editor), unchanged, as an iPhone and iPad application.
# Like ui-hello it has no Objective-C of its own -- SRISHTI_MAIN and
# Application::run() as on a desktop, the ui backend supplying the application
# and scene delegates -- and this project supplies the bundle, its Info.plist
# and its icon.
#
# One build directory per SDK. The Srishti package config picks the device
# libraries (ios/lib) or the simulator libraries (ios-simulator/lib) when CMake
# CONFIGURES, from CMAKE_OSX_SYSROOT:
#
#   cmake -S . -B build-simulator -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphonesimulator -DSrishti_DIR=<root>/sdk/current/cmake
#   cmake --build build-simulator --config Release
#
#   cmake -S . -B build-device -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
#     -DCMAKE_OSX_SYSROOT=iphoneos -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<team id> \
#     -DSrishti_DIR=<root>/sdk/current/cmake
#   open build-device/SrishtiRichTextEditor.xcodeproj
#
# A device build signs with your team and a bundle identifier of your own:
# -DRICHTEXT_BUNDLE_ID=<reverse-DNS id> -- an identifier is registered to one
# team, so the default below is one only the SDK's own team can sign.
cmake_minimum_required(VERSION 3.28)

if(NOT DEFINED CMAKE_OSX_SYSROOT)
  message(FATAL_ERROR
    "Choose the SDK when configuring: -DCMAKE_OSX_SYSROOT=iphonesimulator or "
    "-DCMAKE_OSX_SYSROOT=iphoneos (with -DCMAKE_SYSTEM_NAME=iOS -G Xcode). "
    "Srishti selects its simulator or device libraries at configure time.")
endif()
# The deployment floor the Srishti iOS libraries are built for.
set(CMAKE_OSX_DEPLOYMENT_TARGET "17.0" CACHE STRING "Minimum iOS version")

project(SrishtiRichTextEditor LANGUAGES CXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  message(FATAL_ERROR "Configure with -DCMAKE_SYSTEM_NAME=iOS; this is an iOS application.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RICHTEXT_BUNDLE_ID "com.srishticpp.examples.richtexteditor" CACHE STRING
    "The application's bundle identifier; a device build needs one your team may sign")

# Without -DSrishti_DIR, use the SDK this example is installed in:
# <version>/examples/platform/ios/richtext-editor.
if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../cmake" ABSOLUTE)
endif()
find_package(Srishti CONFIG REQUIRED COMPONENTS ui)

# The editor's sources: the copy the SDK ships beside this file (editor/), or,
# in the Srishti source tree, the desktop example itself -- one program, one copy.
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/editor/com")
  set(RICHTEXT_EDITOR_DIR "${CMAKE_CURRENT_LIST_DIR}/editor")
else()
  get_filename_component(RICHTEXT_EDITOR_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../ui/richtext/editor" ABSOLUTE)
endif()
if(NOT EXISTS "${RICHTEXT_EDITOR_DIR}/com/example/richtexteditor")
  message(FATAL_ERROR "The Rich Text Editor's sources are not at ${RICHTEXT_EDITOR_DIR}.")
endif()
file(GLOB RICHTEXT_EDITOR_SOURCES CONFIGURE_DEPENDS "${RICHTEXT_EDITOR_DIR}/com/example/richtexteditor/*.cpp")
# RecoveryCopyCheck.cpp is the desktop example's windowless self-check, a
# program of its own with its own main; it stays out of the app.
list(FILTER RICHTEXT_EDITOR_SOURCES EXCLUDE REGEX "Check\\.cpp$")

# The icon: an asset catalog Xcode compiles into the bundle.
set(RICHTEXT_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/Assets.xcassets")
add_executable(SrishtiRichTextEditor MACOSX_BUNDLE ${RICHTEXT_EDITOR_SOURCES} ${RICHTEXT_ASSETS})
set_source_files_properties(${RICHTEXT_ASSETS} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
target_include_directories(SrishtiRichTextEditor PRIVATE "${RICHTEXT_EDITOR_DIR}")  # the package root: com/example/richtexteditor/...

set_target_properties(SrishtiRichTextEditor PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "${RICHTEXT_BUNDLE_ID}"
  MACOSX_BUNDLE_BUNDLE_NAME "Rich Text"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "${RICHTEXT_BUNDLE_ID}"
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
  XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"
  XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon")

# Srishti::ui carries the include directory, every archive ui needs in link
# order, and the system frameworks behind them -- UIKit, Metal, AVFoundation
# for Speak among them -- so the application names none itself.
target_link_libraries(SrishtiRichTextEditor PRIVATE Srishti::ui)
