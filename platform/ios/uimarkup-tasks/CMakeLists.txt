# The Tasks application on iOS: the desktop example's own sources
# (examples/uimarkup/com/example/uimarkup/mobile), unchanged, as an iPhone and
# iPad application. Like ui-hello it has no Objective-C of its own --
# SRISHTI_UI_MAIN and Application::run() as on a desktop, the ui backend
# supplying the application and scene delegates -- and this project supplies the
# bundle and its Info.plist.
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
#   open build-device/SrishtiTasks.xcodeproj
#
# A device build signs with your team and a bundle identifier of your own:
# -DTASKS_BUNDLE_ID=<reverse-DNS id> -- an identifier is registered to one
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

project(SrishtiTasks LANGUAGES CXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  message(FATAL_ERROR "Configure with -DCMAKE_SYSTEM_NAME=iOS; this is an iOS application.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TASKS_BUNDLE_ID "com.srishticpp.examples.uimarkuptasks" CACHE STRING
    "The application's bundle identifier; a device build needs one your team may sign")

# Without -DSrishti_DIR, use the SDK this example is installed in:
# <version>/examples/platform/ios/uimarkup-tasks.
if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../cmake" ABSOLUTE)
endif()
find_package(Srishti CONFIG REQUIRED COMPONENTS uimarkup)

# The application's sources: the copy the SDK ships beside this file (tasks/),
# or, in the Srishti source tree, the desktop example itself -- one program, one copy.
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/tasks/com")
  set(TASKS_DIR "${CMAKE_CURRENT_LIST_DIR}/tasks")
else()
  get_filename_component(TASKS_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../uimarkup" ABSOLUTE)
endif()
set(TASKS_PACKAGE "${TASKS_DIR}/com/example/uimarkup/mobile")
if(NOT EXISTS "${TASKS_PACKAGE}/TasksMobile.cpp")
  message(FATAL_ERROR "The Tasks application's sources are not at ${TASKS_PACKAGE}.")
endif()
file(GLOB TASKS_SOURCES CONFIGURE_DEPENDS "${TASKS_PACKAGE}/*.cpp")

add_executable(SrishtiTasks MACOSX_BUNDLE ${TASKS_SOURCES})
target_include_directories(SrishtiTasks PRIVATE "${TASKS_DIR}")  # the package root: com/example/uimarkup/mobile/...

# The views, the style sheet and the translations, compiled in and read through
# the program's opener alone, as on every other platform.
include("${TASKS_PACKAGE}/MobileResources.cmake")
srishti_mobile_resources(SrishtiTasks)

set_target_properties(SrishtiTasks PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "${TASKS_BUNDLE_ID}"
  MACOSX_BUNDLE_BUNDLE_NAME "Tasks"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "${TASKS_BUNDLE_ID}"
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
  XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic")

# Srishti::uimarkup carries ui with it: the include directory, every archive in
# link order, and the system frameworks behind them, so the application names
# none itself.
target_link_libraries(SrishtiTasks PRIVATE Srishti::uimarkup)

# The controller's and the task's reflection, kept in the program from a static
# Srishti so the markup loader finds them when it starts.
srishti_reflection(SrishtiTasks)
