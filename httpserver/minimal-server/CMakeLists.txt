# Minimal Srishti HTTP server -- a standalone, copy-ready starter project.
#
# This builds against an *installed* Srishti SDK. Point CMake at the SDK's cmake
# directory when configuring:
#
#   cmake -S . -B build -DSrishti_DIR=/path/to/srishti/<version>/cmake
#   cmake --build build
#   ./build/srishti-example-httpserver-minimal config
#
# (The in-tree repository build wires the same sources into the examples harness
# via examples/httpserver/CMakeLists.txt, so you do not need this file to build
# it from the repo -- it is here so the directory can be copied out as-is.)
cmake_minimum_required(VERSION 3.28)
project(srishti_minimal_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# COMPONENTS is not optional here, it is the link line: SRISHTI_LIBS is built
# from the components actually requested, so find_package with none leaves it
# EMPTY and target_link_libraries below links nothing. In the repository this
# file still built, because the examples harness compiles these sources through
# examples/httpserver/CMakeLists.txt with SRISHTI_LIBS already populated -- and
# this file exists to be copied out, where nothing populates it.
#
# The list is the resolved closure in link order, as
# resolve_srishti_dependencies reports it for the headers these sources include.
find_package(Srishti CONFIG REQUIRED COMPONENTS
  sdbc httpserver http3 quic nio http net ws log config crypto xml templates
  json context auth collection concurrent util io time unicode lang)

if(NOT SRISHTI_LIBS)
  message(FATAL_ERROR
    "find_package(Srishti) produced no libraries; COMPONENTS is what fills SRISHTI_LIBS")
endif()

# Every source sits beside its header in the package tree under com/: one
# translation unit per handler (com/example/httpserver/minimal/handler/*.cpp),
# plus the shared response helper and main in the package root. GLOB_RECURSE +
# CONFIGURE_DEPENDS re-globs on build, so a newly added source anywhere under
# com/ is picked up.
file(GLOB_RECURSE MINIMAL_SERVER_SOURCES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/com/*.cpp)
add_executable(srishti-example-httpserver-minimal ${MINIMAL_SERVER_SOURCES})

# The glob takes every X.reflect.cpp with the rest. srishti_reflection() makes
# the SR_CLASS each one holds register when the program loads, which is what
# lets JsonMapper, the ORM and the ApplicationContext find the classes.
srishti_reflection(srishti-example-httpserver-minimal)

if(MSVC)
  set_property(TARGET srishti-example-httpserver-minimal PROPERTY
    MSVC_RUNTIME_LIBRARY MultiThreadedDLL)

  target_compile_definitions(
    srishti-example-httpserver-minimal
    PRIVATE _ITERATOR_DEBUG_LEVEL=0)
endif()

add_custom_command(
  TARGET srishti-example-httpserver-minimal
  POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_CURRENT_SOURCE_DIR}/config
    $<TARGET_FILE_DIR:srishti-example-httpserver-minimal>/config
  COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_CURRENT_SOURCE_DIR}/static
    $<TARGET_FILE_DIR:srishti-example-httpserver-minimal>/static
  COMMENT "Copying server configuration and static web console")

# The application's own headers live beside their sources in the package tree
# (com/example/httpserver/minimal) and are referenced by their full package
# path, so this directory is the include root, as a Java source root is.
target_include_directories(srishti-example-httpserver-minimal PRIVATE
  ${SRISHTI_INCLUDE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR})

target_link_directories(srishti-example-httpserver-minimal
  PRIVATE ${SRISHTI_LIBRARY_DIR})
target_link_libraries(srishti-example-httpserver-minimal
  PRIVATE
    ${SRISHTI_LIBS}
    Srishti::debug_visualizers)
