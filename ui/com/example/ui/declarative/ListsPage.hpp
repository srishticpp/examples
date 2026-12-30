// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ListsPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's lists page: lists, combo boxes, segments, a check tree.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_LISTSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_LISTSPAGE_HPP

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
 * The lists and choices of P8 batch 10 declared in markup: a list and a combo box whose rows are a template bound to
 * each person, a list and a combo box over words the document itself declares, a list with no items, disabled
 * controls, a font combo box, segments with icons and a disabled one, a check tree with a locked key, and text fields
 * that complete from the declared words. The buttons change the model under the lists; the bench switches direction,
 * theme, style sheet, the enabled state and reduced motion, and Reset puts everything back. A static-only class.
 */
class ListsPage final {
public:
   ListsPage() = delete;

   /// Registers the page's lists. Later calls do nothing.
   static void registerTypes();

   /// The page's document.
   static String document();

   /// The page's style sheet: the lists', segments' and check tree's colours.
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

#endif // COM_EXAMPLE_UI_DECLARATIVE_LISTSPAGE_HPP
