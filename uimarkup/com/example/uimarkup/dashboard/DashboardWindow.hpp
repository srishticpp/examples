// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DashboardWindow.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The store dashboard's view: its registrations, its translations, its load and its window.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_DASHBOARD_DASHBOARDWINDOW_HPP
#define COM_EXAMPLE_UIMARKUP_DASHBOARD_DASHBOARDWINDOW_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::dashboard {
/// @cond INTERNAL
using com::srishticpp::io::File;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The store dashboard's view, shared by the program and its tests. Its document, style sheet and translations are
 * files in a directory beside the program (`dashboard/`), read by logical name through one opener confined to that
 * directory: the markup loader reads the document and the sheet through it, and the translations' bundle control
 * reads the `.properties` through the same opener. A static-only class.
 */
class DashboardWindow final {
public:
   DashboardWindow() = delete;

   /// The directory beside the running program that holds the dashboard's files.
   static File resources();

   /// Installs the translations in @p directory as the UI strings' provider.
   static void installTranslations(const File& directory);

   /// Loads `dashboard.xml` from @p directory; installTranslations() comes first.
   static LoadedUi load(const File& directory);

   /// The size the window opens at: the playground's work area.
   static Size openingSize();

   /// The least size the window may be given: everything in the view fits and can be seen at it, in either language.
   static Size minimumSize();

   /// Shows the loaded window at openingSize(), never to be made smaller than minimumSize().
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::uimarkup::dashboard

#endif // COM_EXAMPLE_UIMARKUP_DASHBOARD_DASHBOARDWINDOW_HPP
