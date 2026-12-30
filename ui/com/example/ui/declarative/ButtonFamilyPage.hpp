// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ButtonFamilyPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's button-family page: its document, its style sheet, the registrations it
 *              needs and how its window opens, shared by the program and its regression test.
 */

#pragma once

#ifndef COM_EXAMPLE_UI_DECLARATIVE_BUTTONFAMILYPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_BUTTONFAMILYPAGE_HPP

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
 * The button family -- `Switch`, `Chip`, `RadioButton` and `RadioGroup`, `Hyperlink`, `CommandLinkButton`, `CopyButton`
 * and `Separator` -- declared in markup, each in every state of its matrix: as made, selected (visited, for a link),
 * disabled, disabled and selected, and styled by a class the page's style sheet names. A row binds three Wi-Fi
 * controls to one controller property, two ways and read-only. The bar above switches the matrix's direction, the
 * theme, the style sheet and the enabled state, and Reset puts everything back. A static-only class.
 */
class ButtonFamilyPage final {
public:
   ButtonFamilyPage() = delete;

   /// The document: the bar, the matrix and the event log in a SrishtiWindow.
   static String document();

   /// The page's style sheet: the Styled column's class, and rules for :checked, :link and :visited.
   static String styleSheet();

   /// The size the window asks to open at: the whole matrix at its natural width, with room for the event log. A
   /// screen smaller than this fits the window to itself.
   static Size openingSize();

   /// The smallest size the window may be dragged to, unless it opened smaller on a small screen: the matrix and the
   /// event log.
   static Size minimumSize();

   /// Opens the loaded document's window at openingSize(), then holds it to minimumSize() or the size it opened at,
   /// whichever is smaller.
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_BUTTONFAMILYPAGE_HPP
