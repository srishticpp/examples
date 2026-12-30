// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ContainersPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's containers pages: documents, style sheet, registrations and window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_CONTAINERSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_CONTAINERSPAGE_HPP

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
 * Every container tag declared in markup in each state: as made, bound both ways, disabled, bound one way (read-only),
 * styled, and styled while disabled. `--page containers` holds the split views, expansion panels, accordions and group
 * boxes; `--page surfaces` the cards, drawers, scroll views, selection scopes, status bars and resize handles, since
 * all of them together are taller than a laptop's screen. The bar moves the bound values from code, switches the
 * page's direction, the theme, the style sheet and the enabled state, and Reset puts everything back. A static-only
 * class.
 */
class ContainersPage final {
public:
   ContainersPage() = delete;

   /// The first page: split views, expansion panels, accordions and group boxes.
   static String document();

   /// The second page: cards, drawers, scroll views, selection scopes, status bars and resize handles.
   static String surfacesDocument();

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
   /// The window, the bar and the event log around `matrix`, the page's controls laid in a grid, and `below`, any
   /// laid under the grid instead.
   static String frame(const String& subtitle, const String& matrix, const String& below);

   /// The header row of a matrix: the control's name and the six states.
   static String header();
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_CONTAINERSPAGE_HPP
