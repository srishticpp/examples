// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: a store dashboard in markup -- the P9 dashboard example.
//
// The view is markup (resources/dashboard.xml) over a C++ controller: filters for the region and the period, four
// key figures bound to the controller (a sparkline, a counter, a gauge and a progress bar), revenue by day and sales
// by category drawn from the same figures, and the latest orders in a table whose status column is a cell template.
// Record a sale and every figure moves with it; choose an order and the panel beside the table says which. One style
// sheet of theme tokens serves the light and the dark theme, and every caption is a translation, in English or French.
// The document, the sheet and the translations are files beside the program, read only through one opener confined
// to their directory.
#include "com/example/uimarkup/dashboard/DashboardWindow.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupException.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupDiagnostic;
using com::srishticpp::ui::markup::MarkupException;

namespace com::example::uimarkup::dashboard {

/// Loads the dashboard and shows it, or reports why it could not.
class StoreDashboard {
public:
   static void main(sunused const Array<String>& args) {
      const File files = DashboardWindow::resources();

      DashboardWindow::installTranslations(files);
      try {
         // Kept for the life of the program: the window, its bindings and its controller live with the LoadedUi.
         static LoadedUi& loaded = StaticObject<LoadedUi>::of(null);

         loaded = DashboardWindow::load(files);
         DashboardWindow::open(loaded);
      } catch (const MarkupException& failure) {
         for (const MarkupDiagnostic& each : failure.diagnostics()) {
            System::err.println(each.toString());
         }
         Application::exit();
      }
   }
};
} // namespace com::example::uimarkup::dashboard

SRISHTI_UI_MAIN(com::example::uimarkup::dashboard::StoreDashboard)
