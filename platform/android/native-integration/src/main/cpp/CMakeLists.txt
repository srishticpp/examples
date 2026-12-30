# The JNI integration patterns a real Srishti Android app needs. Built by Gradle
# once per ABI; see hello-srishti/ for the parts of this file every example
# shares.
cmake_minimum_required(VERSION 3.22.1)
project(srishti_native_integration LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../../../../cmake" ABSOLUTE)
endif()

find_package(Srishti CONFIG REQUIRED COMPONENTS lang)

add_library(srishtinativeintegration SHARED
  native_integration_jni.cpp
  com/example/integration/JniBridge.cpp
  com/example/integration/LogcatOutput.cpp
  com/example/integration/TextService.cpp)

# Each C++ class sits in its Java package folder under src/main/cpp
# (com/example/integration/ is com::example::integration) and is included by that full path.
target_include_directories(srishtinativeintegration PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

# liblog for LogcatOutput. Srishti::lang already names it for the crash
# handler, but this code calls it directly, so it says so itself.
target_link_libraries(srishtinativeintegration PRIVATE Srishti::lang log)
target_link_options(srishtinativeintegration PRIVATE "-Wl,-z,max-page-size=16384")

# With -DSRISHTI_LINKAGE=shared the app links the SDK's shared libraries, which
# then have to travel in the APK. SRISHTI_LIBS holds what this app actually
# uses -- shared linkage records only that -- so only those are copied, into the
# per-ABI directory the Gradle build packages from.
if(SRISHTI_LINKAGE STREQUAL "shared" AND DEFINED SRISHTI_JNILIBS_DIR)
  add_custom_command(TARGET srishtinativeintegration POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}")
  foreach(_srishti_library IN LISTS SRISHTI_LIBS)
    if(_srishti_library MATCHES "\\.so$")
      add_custom_command(TARGET srishtinativeintegration POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_srishti_library}" "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}/")
    endif()
  endforeach()
endif()
