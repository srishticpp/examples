cmake_minimum_required(VERSION 3.28)
# CXX only here. The plugin example builds a dynamic plugin against the pure-C
# plugin ABI and needs C, but declaring it up front makes CMake locate and
# validate a C compiler on EVERY configure -- including installs without the
# Plugin feature, and iOS, where that target is disabled anyway. C is enabled
# in plugin/CMakeLists.txt, next to the target that needs it.
project(srishti_examples LANGUAGES CXX)

# These examples build against an installed SrishtiCpp SDK. Set the SRISHTI_SDK environment variable to the SDK's
# root, which `srishti sdk info` prints, or pass -DSrishti_DIR=<root>/cmake.
if(NOT DEFINED Srishti_DIR AND DEFINED ENV{SRISHTI_SDK})
  set(Srishti_DIR "$ENV{SRISHTI_SDK}/cmake")
endif()

# Every module publishes an imported target, so request a component for each
# directory that is present. The installed set follows the modules selected at
# install time, so a directory may be absent -- and `apps` is not a module.
file(GLOB _srishti_example_dirs RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
     "${CMAKE_CURRENT_SOURCE_DIR}/*")
foreach(_component IN LISTS _srishti_example_dirs)
  # `apps` and `tools` are not modules, and neither is `platform` -- Android and
  # iOS applications with their own Gradle and Xcode builds, never part of this
  # host project; a dot-directory is editor or VCS state; and a build tree
  # created here by the documented `cmake -S . -B build` must never be mistaken
  # for a module.
  if(_component STREQUAL "apps" OR _component STREQUAL "tools" OR
     _component STREQUAL "platform" OR
     _component MATCHES "^\\." OR
     _component MATCHES "^(build|cmake-build|out|_build)")
    continue()
  endif()
  if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${_component}")
    list(APPEND _srishti_components ${_component})
  endif()
endforeach()

# A directory can be present while its module is NOT installed. On macOS each
# module's examples are their own installer component, so a deselected module
# takes its directory with it -- but the Windows MSI ships examples\ as ONE
# feature, so deselecting a module in the WiX feature tree leaves its example
# directory behind with no headers or library to build against. Asking for it
# with REQUIRED would fail the whole tree.
#
# So ask WITHOUT REQUIRED first and keep only what the SDK actually provides.
find_package(Srishti CONFIG QUIET COMPONENTS ${_srishti_components})
set(_srishti_available "")
foreach(_component IN LISTS _srishti_components)
  if(Srishti_${_component}_FOUND)
    list(APPEND _srishti_available ${_component})
  else()
    message(STATUS
      "Skipping examples/${_component}: the ${_component} module is not installed")
  endif()
endforeach()
set(_srishti_components ${_srishti_available})
find_package(Srishti CONFIG REQUIRED COMPONENTS ${_srishti_components})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include("${CMAKE_CURRENT_LIST_DIR}/SrishtiExampleHelpers.cmake")
include(CTest)

# One directory per Srishti module, named exactly as the module is named in an
# include path and in the installed library.
foreach(_module
        lang collection concurrent io nio time util math
        cache context crypto net sdbc testing testingjson testingreport
        testingcli testinghttp testingui uimarkup unicode event observability resilience
        messaging compute image audio video textcheck speech sensors
        biometric serial bluetooth ui validate csv json xml
        templates storage jwt pdf workflow plugin config log
        httpclient oauth httpserver httpgateway web wsclient mail smtpclient
        imapclient ldapclient sshclient sftpclient postgres mcpclient mcpserver auth)
  # `apps` has no component of its own; its own CMakeLists gates each app.
  if(NOT IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${_module}")
    continue()
  endif()
  if(_module STREQUAL "apps" OR _module IN_LIST _srishti_components)
    add_subdirectory(${_module})
  endif()
endforeach()
