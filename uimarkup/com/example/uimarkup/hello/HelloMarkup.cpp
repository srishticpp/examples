// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: Getting Started with Declarative UI -- a window loaded from ui/main.xml beside the program.
//
// The program loads the document through an opener confined to
// the ui directory, and shows the window. A document that fails its checks is reported diagnostic by diagnostic and
// nothing is built. Type a name and press the button: the controller's greet() handler answers.
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::io::File;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupDiagnostic;
using com::srishticpp::ui::markup::MarkupException;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;

namespace com::example::uimarkup::hello {

/// Loads ui/main.xml and shows its window, or reports why it could not.
class HelloMarkup {
public:
   static void main(sunused const Array<String>& args) {

      // The documents beside the executable, read by logical name and never outside the directory.
      const File         views(File(Process::currentExecutablePath()).getParentFile(), "ui"_s);
      const MarkupLoader loader(MarkupLoadOptions().withOpener(ConfinedDirectory(views).opener()));

      try {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& loaded = StaticObject<LoadedUi>::of(loader.load("main.xml"_s));

         loaded.show();
      } catch (const MarkupException& failure) {
         // Every problem the checks found, in document order, before anything was built.
         for (const MarkupDiagnostic& each : failure.diagnostics()) {
            System::err.println(each.toString());
         }
         Application::exit();
      }
   }
};
} // namespace com::example::uimarkup::hello

SRISHTI_UI_MAIN(com::example::uimarkup::hello::HelloMarkup)
