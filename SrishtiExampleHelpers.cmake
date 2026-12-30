# Helpers shared by examples that consume an installed Srishti SDK.
set(_SRISHTI_EXAMPLES_ROOT "${CMAKE_CURRENT_LIST_DIR}")

# Who owns a header, read once. First the SDK's own table, the one srishtic
# links by (share/srishti/srishtic-sdk.json "headerModules": a header's path
# below include/, or the directory all of whose headers one module installs,
# -> the module). It names every public package, so crypto's
# com/srishticpp/security/ is crypto's although crypto's namespace is
# com::srishticpp::crypto. Then, for an SDK without it, the include-path prefix
# of every module's namespace from the index that ships beside these helpers:
# "com/srishticpp/http/client/" -> httpclient.
function(_srishti_example_namespace_table)
  get_property(_loaded GLOBAL PROPERTY _SRISHTI_EXAMPLE_NAMESPACES_LOADED)
  if(_loaded)
    return()
  endif()
  set(_owners "")
  set(_sdk_metadata "${SRISHTI_VERSION_DIR}/share/srishti/srishtic-sdk.json")
  if(DEFINED SRISHTI_VERSION_DIR AND EXISTS "${_sdk_metadata}")
    file(READ "${_sdk_metadata}" _sdk_json)
    string(JSON _headers ERROR_VARIABLE _no_headers GET "${_sdk_json}" headerModules)
    if(NOT _no_headers)
      string(JSON _count LENGTH "${_headers}")
      if(_count GREATER 0)
        math(EXPR _last "${_count} - 1")
        foreach(_i RANGE ${_last})
          string(JSON _path MEMBER "${_headers}" ${_i})
          string(JSON _owner GET "${_headers}" "${_path}")
          list(APPEND _owners "${_path}=${_owner}")
        endforeach()
      endif()
    endif()
  endif()
  set_property(GLOBAL PROPERTY _SRISHTI_EXAMPLE_HEADER_OWNERS "${_owners}")
  set(_prefixes "")
  set(_index "${_SRISHTI_EXAMPLES_ROOT}/index.json")
  if(EXISTS "${_index}")
    file(READ "${_index}" _json)
    string(JSON _count LENGTH "${_json}" modules)
    if(_count GREATER 0)
      math(EXPR _last "${_count} - 1")
      foreach(_i RANGE ${_last})
        string(JSON _name GET "${_json}" modules ${_i} name)
        string(JSON _namespace ERROR_VARIABLE _missing GET "${_json}" modules ${_i} namespace)
        if(_missing OR _namespace STREQUAL "")
          continue()
        endif()
        string(REPLACE "::" "/" _prefix "${_namespace}")
        list(APPEND _prefixes "${_prefix}/=${_name}")
      endforeach()
    endif()
  endif()
  set_property(GLOBAL PROPERTY _SRISHTI_EXAMPLE_NAMESPACES "${_prefixes}")
  set_property(GLOBAL PROPERTY _SRISHTI_EXAMPLE_NAMESPACES_LOADED TRUE)
endfunction()

# The Srishti modules an example links: the module its directory is named for,
# and every module whose headers its sources include -- following its own
# com/example headers, since an example's helper class may reach a module the
# entry point never names. Each module's target brings its own closure, so this
# is the whole link: an example of lang never needs a desktop library because
# the project beside it also builds ui.
function(_srishti_example_modules out_var)
  _srishti_example_namespace_table()
  get_property(_owners GLOBAL PROPERTY _SRISHTI_EXAMPLE_HEADER_OWNERS)
  get_property(_prefixes GLOBAL PROPERTY _SRISHTI_EXAMPLE_NAMESPACES)
  set(_modules "")
  file(RELATIVE_PATH _relative "${_SRISHTI_EXAMPLES_ROOT}" "${CMAKE_CURRENT_SOURCE_DIR}")
  string(REGEX REPLACE "/.*" "" _directory_module "${_relative}")
  if(TARGET Srishti::${_directory_module})
    list(APPEND _modules "${_directory_module}")
  endif()
  set(_pending "")
  foreach(_source IN LISTS ARGN)
    get_filename_component(_path "${_source}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
    list(APPEND _pending "${_path}")
  endforeach()
  set(_seen "")
  while(_pending)
    list(POP_FRONT _pending _file)
    if(_file IN_LIST _seen OR NOT EXISTS "${_file}")
      continue()
    endif()
    list(APPEND _seen "${_file}")
    # The link set is decided here, at configure time: an edit that adds an
    # include of another module must configure again, or the build that
    # compiles it links without that module.
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_file}")
    file(STRINGS "${_file}" _includes REGEX "^[ \t]*#[ \t]*include[ \t]*\"com/(srishticpp|example)/")
    foreach(_line IN LISTS _includes)
      string(REGEX REPLACE "^[^\"]*\"([^\"]+)\".*" "\\1" _header "${_line}")
      if(_header MATCHES "^com/example/")
        list(APPEND _pending "${CMAKE_CURRENT_SOURCE_DIR}/${_header}")
        continue()
      endif()
      # The SDK's table by the header's own path, then by its directory, as
      # srishtic looks a header up.
      set(_best "")
      get_filename_component(_header_directory "${_header}" DIRECTORY)
      foreach(_key IN ITEMS "${_header}" "${_header_directory}")
        if(_best)
          break()
        endif()
        foreach(_entry IN LISTS _owners)
          string(FIND "${_entry}" "${_key}=" _at)
          if(_at EQUAL 0)
            string(LENGTH "${_key}=" _key_length)
            string(SUBSTRING "${_entry}" ${_key_length} -1 _best)
            break()
          endif()
        endforeach()
      endforeach()
      # Otherwise the longest namespace prefix names the module: http/client/ before http/.
      if(NOT _best)
        set(_best_length 0)
        foreach(_entry IN LISTS _prefixes)
          string(REPLACE "=" ";" _pair "${_entry}")
          list(GET _pair 0 _prefix)
          list(GET _pair 1 _module)
          string(LENGTH "${_prefix}" _length)
          string(FIND "${_header}" "${_prefix}" _at)
          if(_at EQUAL 0 AND _length GREATER _best_length)
            set(_best "${_module}")
            set(_best_length ${_length})
          endif()
        endforeach()
      endif()
      if(_best AND TARGET Srishti::${_best} AND NOT _best IN_LIST _modules)
        list(APPEND _modules "${_best}")
      endif()
    endforeach()
  endwhile()
  set(${out_var} "${_modules}" PARENT_SCOPE)
endfunction()

function(srishti_example name)
  add_executable(${name} ${ARGN})
  target_include_directories(${name} PRIVATE ${SRISHTI_INCLUDE_DIR})
  # An example's own classes live in its module's package tree,
  # <module>/com/example/<module>/..., and are included by that full path
  # ("com/example/json/mapper/Person.hpp"), so the module directory -- the one
  # whose CMakeLists.txt declares the target -- is the include root.
  target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  _srishti_example_modules(_srishti_modules ${ARGN})
  if(_srishti_modules)
    list(TRANSFORM _srishti_modules PREPEND "Srishti::")
    target_link_libraries(${name} PRIVATE ${_srishti_modules})
  else()
    # Nothing recognised (an SDK whose config makes no module targets): the
    # whole requested link set, as before.
    target_link_directories(${name} PRIVATE ${SRISHTI_LIBRARY_DIR})
    target_link_libraries(${name} PRIVATE ${SRISHTI_LIBS})
  endif()
  # The module targets carry SRISHTI_SHARED for a shared linkage; the fallback
  # above names library files, so it arrives through SRISHTI_DEFINITIONS too.
  # Without it MSVC references the SDK's static data as local and the link fails.
  target_compile_definitions(${name} PRIVATE ${SRISHTI_DEFINITIONS})
  if(COMMAND srishti_configure_test_license_boundary)
    srishti_configure_test_license_boundary(${name})
  endif()
endfunction()

function(srishti_ui_example name)
  if(ANDROID OR CMAKE_SYSTEM_NAME STREQUAL "Android" OR
     CMAKE_SYSTEM_NAME STREQUAL "iOS")
    message(FATAL_ERROR "${name} is a desktop-only Srishti UI example")
  endif()
  if(DEFINED SRISHTI_UI_AVAILABLE AND NOT SRISHTI_UI_AVAILABLE)
    message(FATAL_ERROR
      "${name} requires an SDK installed with the Desktop UI feature")
  endif()
  srishti_example(${name} ${ARGN})
  if(APPLE)
    # An identifier as well as a bundle: macOS refuses to present a file
    # chooser on behalf of a host that has none, so without this every
    # example that opens one is answered "unavailable" instead.
    set_target_properties(${name} PROPERTIES
      MACOSX_BUNDLE TRUE
      MACOSX_BUNDLE_GUI_IDENTIFIER "com.srishticpp.examples.${name}"
      MACOSX_BUNDLE_BUNDLE_NAME "${name}")
  elseif(WIN32)
    set_target_properties(${name} PROPERTIES WIN32_EXECUTABLE TRUE)
    if(MSVC)
      # /subsystem:windows suppresses the console window but makes the CRT look
      # for WinMain; SRISHTI_MAIN defines main(), so use the console entry point.
      target_link_options(${name} PRIVATE "/ENTRY:mainCRTStartup")
    endif()
  endif()
endfunction()
