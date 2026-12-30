// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MenusPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's menus page: menus, commands, tool bars, the palette and the find bar.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_MENUSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_MENUSPAGE_HPP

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
 * The menus and commands of P8 batch 8 declared in markup. The shell's menu bar holds File, Edit and View menus --
 * items, separators, a submenu, check and radio items -- whose commands are defined once in `<s:define>` and named by
 * reference, the Save command asking its controller whether it may run. Below the bench a tool bar area places two
 * tool bars, one starting hidden; a split button opens a menu; a row has a context menu; a find bar searches an
 * editor; and a button shows a command palette the page defines. Every command, action and change is logged; the
 * bench switches direction, theme, style sheet, the enabled state and reduced motion, and Reset puts everything back.
 * A static-only class.
 */
class MenusPage final {
public:
   MenusPage() = delete;

   /// The page's document: the menus, tool bars, palette, find bar and the event log in a SrishtiWindow.
   static String document();

   /// The page's style sheet: the menus' and tool bars' colours.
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

#endif // COM_EXAMPLE_UI_DECLARATIVE_MENUSPAGE_HPP
