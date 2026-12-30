// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: customer management in markup, with its logic in a C++ controller and model.
//
// The window is ui/customers.xml: a table of customers whose cells are templates bound to each row's record, a search
// field filtering it through a sort-and-filter proxy, and a detail form bound two ways to an edit buffer and validated
// as it is typed. Adding, editing and deleting are steps of an undo history; a menu bar and a tool bar carry the same
// commands; the list and the form are two pages the controller moves between. ui/styles/customers.css styles it in
// light and dark, and the string bundles in ui/strings word it in English, Spanish and Arabic, which mirrors it.
#include "com/example/uimarkup/customers/CustomersWindow.hpp"
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupException.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupDiagnostic;
using com::srishticpp::ui::markup::MarkupException;

namespace com::example::uimarkup::customers {

/// Installs the strings, loads ui/customers.xml and shows its window, or reports why it could not.
class CustomersApp {
public:
   static void main(sunused const Array<String>& args) {
      const CustomersWindow::Opener opener = ConfinedDirectory(CustomersWindow::resourceDirectory()).opener();

      CustomersWindow::installStrings(opener);
      try {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& loaded = StaticObject<LoadedUi>::of(CustomersWindow::load(opener));

         CustomersWindow::open(loaded);
      } catch (const MarkupException& failure) {
         for (const MarkupDiagnostic& each : failure.diagnostics()) {
            System::err.println(each.toString());
         }
         Application::exit();
      }
   }
};
} // namespace com::example::uimarkup::customers

SRISHTI_UI_MAIN(com::example::uimarkup::customers::CustomersApp)
