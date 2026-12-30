// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LayoutsPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's layouts page: its document, its style sheet and how its window opens,
 *              shared by the program and its regression test.
 */

#pragma once

#ifndef COM_EXAMPLE_UI_DECLARATIVE_LAYOUTSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_LAYOUTSPAGE_HPP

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
 * Every layout tag -- `Row`, `Column`, `Grid`, `WrapLayout`, `FormLayout`, `SplitLayout`, `Stack`, `BorderLayout`,
 * `DockLayout` and `AbsoluteLayout` -- declared in markup with the child constraints each takes: a form of named,
 * required, hinted, trailing and spanning rows; a resizable, collapsible split with a pane that opens folded; docked and
 * bordered panes; an overlay; fixed rectangles; and chips that wrap. The bar switches the page's direction, the theme,
 * the style sheet (which colours the split's seam and the form's required mark) and the enabled state, adds chips to
 * the wrap from code, and Reset puts everything back. A static-only class.
 */
class LayoutsPage final {
public:
   LayoutsPage() = delete;

   /// The document: the bar, the layouts and the event log in a SrishtiWindow.
   static String document();

   /// The page's style sheet: the split's seam, the form's required mark and the panes' frames.
   static String styleSheet();

   /// The size the window asks to open at.
   static Size openingSize();

   /// The smallest size the window may be dragged to, unless it opened smaller on a small screen.
   static Size minimumSize();

   /// Opens the loaded document's window at openingSize(), then holds it to minimumSize() or the size it opened at,
   /// whichever is smaller.
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_LAYOUTSPAGE_HPP
