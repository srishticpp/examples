# Reading APK assets from Srishti code. Built by Gradle once per ABI; see
# hello-srishti/ for the parts of this file every example shares.
cmake_minimum_required(VERSION 3.22.1)
project(srishti_assets LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED Srishti_DIR)
  get_filename_component(Srishti_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../../../../cmake" ABSOLUTE)
endif()

find_package(Srishti CONFIG REQUIRED COMPONENTS lang io)

add_library(srishtiassets SHARED
  assets_jni.cpp
  com/example/assets/ApkAssets.cpp
  com/example/assets/StationCatalog.cpp)

# Each C++ class sits in its Java package folder under src/main/cpp
# (com/example/assets/ is com::example::assets) and is included by that full path.
target_include_directories(srishtiassets PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

# libandroid provides AAssetManager; it is the app's dependency, not Srishti's.
target_link_libraries(srishtiassets PRIVATE Srishti::io Srishti::lang android)
target_link_options(srishtiassets PRIVATE "-Wl,-z,max-page-size=16384")

# With -DSRISHTI_LINKAGE=shared the app links the SDK's shared libraries, which
# then have to travel in the APK. SRISHTI_LIBS holds what this app actually
# uses -- shared linkage records only that -- so only those are copied, into the
# per-ABI directory the Gradle build packages from.
if(SRISHTI_LINKAGE STREQUAL "shared" AND DEFINED SRISHTI_JNILIBS_DIR)
  add_custom_command(TARGET srishtiassets POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}")
  foreach(_srishti_library IN LISTS SRISHTI_LIBS)
    if(_srishti_library MATCHES "\\.so$")
      add_custom_command(TARGET srishtiassets POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_srishti_library}" "${SRISHTI_JNILIBS_DIR}/${ANDROID_ABI}/")
    endif()
  endforeach()
endif()
