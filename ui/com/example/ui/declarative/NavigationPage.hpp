// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: NavigationPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's navigation pages: documents, style sheet, registrations and window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_NAVIGATIONPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_NAVIGATIONPAGE_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * Every navigation control declared in markup in each state: as made, bound both ways to the controller, bound one
 * way, disabled, styled, and styled while disabled. The navigation page holds breadcrumbs, pagers, page indicators and
 * navigation rails; the tabs page tab views and swipe views, each with the indicator that follows it. The bar moves
 * the bound values from code, switches the page's direction, the theme, the style sheet and the enabled state, and
 * Reset puts everything back. A static-only class.
 */
class NavigationPage final {
public:
   NavigationPage() = delete;

   /// The navigation page's document: the bar, the matrix and the event log in a SrishtiWindow.
   static String document();

   /// The tabs page's document: the same bar and event log around the tab views and swipe views. A page of their own,
   /// since a tab view and a swipe view with its pages are each as tall as a rail.
   static String tabsDocument();

   /// The pages' style sheet: the Styled columns' colours.
   static String styleSheet();

   /// The size the window asks to open at.
   static Size openingSize();

   /// The smallest size the window may be dragged to, unless it opened smaller on a small screen.
   static Size minimumSize();

   /// Opens the loaded document's window at openingSize(), then holds it to minimumSize() or the size it opened at,
   /// whichever is smaller.
   static void open(const LoadedUi& loaded);

private:
   /// The window, the bar and the event log around `matrix`, the page's controls.
   static String frame(const String& subtitle, const String& matrix);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_NAVIGATIONPAGE_HPP
