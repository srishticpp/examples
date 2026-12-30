# The C++ examples live in their package tree, com/example/plugin/...; paths are
# relative to this directory, which srishti_example makes the include root. The
# plain-C plugin stays in dynamic/: it belongs to no C++ package and is built
# exactly as a third party would build it.
srishti_example(PluginPaymentDemo
                com/example/plugin/PluginPaymentDemo.cpp
                com/example/plugin/PaymentProvider.cpp
                com/example/plugin/ReserveStockStep.cpp
                com/example/plugin/InventoryPlugin.cpp
                com/example/plugin/StripeProvider.cpp
                com/example/plugin/ChargeCardStep.cpp
                com/example/plugin/StripePaymentPlugin.cpp
                com/example/plugin/EventPrinter.cpp)

# === A real dynamic plugin, built as its own shared library ===
# It compiles against the installed C ABI header and links nothing from the
# framework -- exactly what a plugin shipped by a third party looks like. iOS
# forbids loading third-party dynamic libraries, so the pair is desktop and
# Android only.
if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
  # Enabled here rather than in the root project(): this is the only C source
  # in the tree, so a configure that never reaches it must not require a C
  # compiler.
  enable_language(C)
  add_library(PluginEchoLibrary MODULE dynamic/EchoPlugin.c)
  target_include_directories(PluginEchoLibrary PRIVATE ${SRISHTI_INCLUDE_DIR})
  # SrishtiPluginAbi.h makes SRISHTI_PLUGIN_EXPORT __declspec(dllexport) only for
  # a plugin that says it is one; without this the Windows DLL exports nothing
  # and the host refuses it for a missing srishtiPluginDescriptor.
  target_compile_definitions(PluginEchoLibrary PRIVATE SRISHTI_PLUGIN_EXPORTS)
  set_target_properties(PluginEchoLibrary PROPERTIES
    C_STANDARD 11
    PREFIX ""
    OUTPUT_NAME "srishti-echo-plugin")
  if(APPLE)
    # CMake defaults a MODULE library to .so on macOS; the loader documents
    # .dylib, so keep the two in agreement.
    set_target_properties(PluginEchoLibrary PROPERTIES SUFFIX ".dylib")
  endif()

  srishti_example(PluginDynamicHostDemo
                  com/example/plugin/PluginDynamicHostDemo.cpp
                  com/example/plugin/DynamicEventPrinter.cpp)
  add_dependencies(PluginDynamicHostDemo PluginEchoLibrary)

  # The demo writes its own manifest beside the library, so the example is
  # self-contained and always names the file the build actually produced. A real
  # deployment ships that JSON alongside the plugin instead.
  target_compile_definitions(PluginDynamicHostDemo PRIVATE
    SRISHTI_PLUGIN_DEMO_LIBRARY_DIR="$<TARGET_FILE_DIR:PluginEchoLibrary>"
    SRISHTI_PLUGIN_DEMO_LIBRARY_NAME="$<TARGET_FILE_NAME:PluginEchoLibrary>")
endif()
