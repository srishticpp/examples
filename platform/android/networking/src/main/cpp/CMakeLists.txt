# Srishti's HTTP client inside an Android app. Built by Gradle once per ABI;
# see hello-srishti/ for the parts of this file every example shares.
cmake_minimum_required(VERSION 3.22.1)
project(srishti_networking LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../../../../cmake" ABSOLUTE)
endif()

# httpclient brings net, crypto and the bundled OpenSSL archives with it.
find_package(Srishti CONFIG REQUIRED COMPONENTS lang httpclient)

add_library(srishtinetworking SHARED
  networking_jni.cpp
  com/example/networking/PageProbe.cpp)

# Each C++ class sits in its Java package folder under src/main/cpp
# (com/example/networking/ is com::example::networking) and is included by that full path.
target_include_directories(srishtinetworking PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(srishtinetworking PRIVATE Srishti::httpclient Srishti::lang)
target_link_options(srishtinetworking PRIVATE "-Wl,-z,max-page-size=16384")

# With -DSRISHTI_LINKAGE=shared the app links the SDK's shared libraries, which
# then have to travel in the APK. SRISHTI_LIBS holds what this app actually
# uses -- shared linkage records only that -- so only those are copied, into the
# per-ABI directory the Gradle build packages from.
if(SRISHTI_LINKAGE STREQUAL "shared" AND DEFINED SRISHTI_JNILIBS_DIR)
  add_custom_command(TARGET srishtinetworking POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}")
  foreach(_srishti_library IN LISTS SRISHTI_LIBS)
    if(_srishti_library MATCHES "\\.so$")
      add_custom_command(TARGET srishtinetworking POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_srishti_library}" "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}/")
    endif()
  endforeach()
endif()
