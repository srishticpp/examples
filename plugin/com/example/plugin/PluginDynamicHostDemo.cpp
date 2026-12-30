// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Plugin: host a separately built plugin shared library.
//
// The plugin loaded here is `dynamic/EchoPlugin.c` — plain C, compiled into its
// own shared library, linking nothing from the framework. The host never names
// a symbol in it beyond the three published entry points, and no C++ type,
// exception, or standard-library object crosses the boundary in either
// direction.
#include "com/example/plugin/DynamicEventPrinter.hpp"

#include "com/srishticpp/config/Config.hpp"
#include "com/srishticpp/SrishtiVersion.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonArray.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/plugin/PluginManager.hpp"
#include "com/srishticpp/plugin/PluginManifest.hpp"
#include "com/srishticpp/plugin/PluginState.hpp"
#include "com/srishticpp/plugin/SrishtiPluginAbi.h"
#include "com/srishticpp/workflow/Workflow.hpp"
#include "com/srishticpp/workflow/WorkflowContext.hpp"
#include "com/srishticpp/workflow/WorkflowResult.hpp"

// Built by the examples CMake project, the plugin library's directory and file
// name arrive as -D macros naming the library that project just built. Built on
// its own -- `srishtic -I. com/example/plugin/PluginDynamicHostDemo.cpp
// com/example/plugin/DynamicEventPrinter.cpp` from the SDK's examples/plugin -- the
// demo looks in its working directory for the conventional name, so compile
// dynamic/EchoPlugin.c with the C compiler under that name and run from there:
//
//    cc -shared -fPIC -I<sdk>/include dynamic/EchoPlugin.c -o srishti-echo-plugin.dylib
//    (.so on Linux; on Windows: cl /LD /I<sdk>\include dynamic\EchoPlugin.c
//     /Fe:srishti-echo-plugin.dll)
#ifndef SRISHTI_PLUGIN_DEMO_LIBRARY_DIR
#  define SRISHTI_PLUGIN_DEMO_LIBRARY_DIR    "."
#endif
#ifndef SRISHTI_PLUGIN_DEMO_LIBRARY_NAME
#  if defined(_WIN32)
#     define SRISHTI_PLUGIN_DEMO_LIBRARY_NAME    "srishti-echo-plugin.dll"
#  elif defined(__APPLE__)
#     define SRISHTI_PLUGIN_DEMO_LIBRARY_NAME    "srishti-echo-plugin.dylib"
#  else
#     define SRISHTI_PLUGIN_DEMO_LIBRARY_NAME    "srishti-echo-plugin.so"
#  endif
#endif

using namespace com::srishticpp::config;
using namespace com::srishticpp::io;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using com::srishticpp::plugin::PluginDescriptor;
using com::srishticpp::plugin::PluginManager;
using com::srishticpp::plugin::PluginManifest;
using com::srishticpp::plugin::PluginState;
using com::srishticpp::plugin::PluginVersion;
using namespace com::srishticpp::workflow;

namespace com::example::plugin {

/** Loads one dynamic plugin and runs the workflow step it contributes. */
class PluginDynamicHostDemo {
public:
   static void main(sunused const Array<String>& args) {
      File declaration = writeManifest();

      try {
         run(declaration);
      } catch (...) {
         (void)declaration.deleteFile();
         throw;
      }
      (void)declaration.deleteFile();
   }

private:

   /** Loads the plugin @p declaration describes, runs its step and unloads it. */
   static void run(const File& declaration) {
      PluginManager manager = PluginManager::create("dynamic-host"_s,
                                                    PluginVersion(1_si, 0_si, 0_si));

      // The plugin reads "greeting" from its own section and nothing else.
      JsonObject section;
      JsonObject plugins;
      JsonObject root;

      section.put("greeting"_s, "Bonjour"_s);
      plugins.put("echo-plugin"_s, section);
      root.put("plugins"_s, plugins);
      manager.setConfiguration(Config(root));

      manager.addEventListener(SafePointer<DynamicEventPrinter>::create());

      // 1. Read the manifest. Nothing is mapped into the process yet.
      const PluginManifest manifest = PluginManifest::load(declaration);

      System::out.println("Manifest: "_s + manifest.toString());
      System::out.println("  library:      "_s + manifest.getLibraryFile().getPath());
      System::out.println("  framework:    "_s
                          + manifest.getFrameworkVersion().toString());
      System::out.println("  architecture: "_s + manifest.getArchitecture());

      // 2. Validate and load. Every ABI, API, framework, architecture, and
      //    identity check happens inside this call.
      const PluginDescriptor descriptor = manager.installDynamicPlugin(declaration);

      System::out.formatln(
         "Installed {} {} from {}"_s,
         descriptor.getId(), descriptor.getVersion().toString(), descriptor.getVendor());

      // 3. From here the plugin is indistinguishable from a static one.
      manager.startAll();
      System::out.println("State: "_s
                          + PluginState::name(manager.getState(descriptor.getId())));

      Array<String> stepNames = Array<String>::of("echo"_s);

      Workflow        greeting = manager.buildWorkflow("greeting"_s, stepNames);
      WorkflowContext context  = WorkflowContext::create("greeting"_s);

      context.putString("name"_s, "Srishti"_s);

      const WorkflowResult result = greeting.execute(context);

      System::out.println("Workflow: "_s + WorkflowStatus::name(result.getStatus()));
      System::out.println("  greeting: "_s
                          + context.getString("greeting"_s, String::EMPTY));

      // 4. The workflow still holds the plugin's step, so unloading is refused.
      System::out.println("Unload blocked by: "_s
                          + manager.getUnloadBlocker(descriptor.getId()));

      greeting = Workflow(null);

      System::out.println("After releasing the workflow, blocker is empty: "_s
                          + String::valueOf(
                             manager.getUnloadBlocker(descriptor.getId()).isEmpty()));

      manager.unloadAll();
      System::out.formatln(
         "State: {}, steps={}"_s,
         PluginState::name(manager.getState(descriptor.getId())), manager.getWorkflowStepNames().length());
   }

   /**
    * Writes the manifest a real deployment would ship beside the plugin.
    *
    * The framework version and architecture come from the same ABI macros the
    * plugin itself compiled, so the manifest cannot drift from the library it
    * describes.
    */
   static File writeManifest() {
      // Braces, not parentheses: File directory(String(...)) parses as a function
      // declaration, not a variable (the most vexing parse).
      const File directory{ String(SRISHTI_PLUGIN_DEMO_LIBRARY_DIR) };
      const File library(directory, String(SRISHTI_PLUGIN_DEMO_LIBRARY_NAME));

      if (!library.exists()) {
         // The loader would refuse the manifest a step later; say what to do first.
         throw IllegalStateException(String::format(
                                        "Plugin library not found: {}{}"_s,
                                        library.getPath(),
                                        " -- build dynamic/EchoPlugin.c as that file "_s
                                        "(see the comment at the top of this example) "
                                        "or build the demo with the examples CMake project"_s));
      }

      JsonObject manifest;
      JsonArray  capabilities;

      capabilities.add("workflow-step"_s);

      manifest.put("abiVersion"_s, static_cast<sint>(SRISHTI_PLUGIN_ABI_VERSION));
      manifest.put("library"_s, String(SRISHTI_PLUGIN_DEMO_LIBRARY_NAME));
      manifest.put("id"_s, "echo-plugin"_s);
      manifest.put("version"_s, "1.0.0"_s);
      manifest.put("apiVersion"_s, 1_si);
      manifest.put("frameworkVersion"_s, com::srishticpp::SrishtiVersion::string());
      manifest.put("architecture"_s, String(SRISHTI_PLUGIN_ARCHITECTURE));
      manifest.put("name"_s, "Echo Plugin"_s);
      manifest.put("vendor"_s, "Srishti"_s);
      manifest.put("description"_s,
                   "Contributes a workflow step that echoes a greeting"_s);
      manifest.put("capabilities"_s, capabilities);

      // A new file with a name of its own beside the library, so nothing that exists is overwritten.
      const File manifestFile = Files::createTempFile(directory, "echo-plugin-"_s, ".json"_s);

      Files::writeString(manifestFile, Json::stringify(manifest));
      return(manifestFile);
   }
};
} // namespace com::example::plugin

SRISHTI_MAIN(com::example::plugin::PluginDynamicHostDemo)
