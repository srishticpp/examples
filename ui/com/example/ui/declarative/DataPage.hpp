// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DataPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's data views page: document, style sheet, registrations and window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_DATAPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_DATAPAGE_HPP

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
 * The data views of P8 batch 11 declared in markup: a table whose columns are declared, one of them made of cell
 * templates with a button, an empty table, a tree with columns and a value the controller gives, a tree whose rows are
 * a template, a column view with a template, and an undo history following a stack. The buttons change the models;
 * the bench switches direction, theme, style sheet, the enabled state and reduced motion, and Reset puts everything
 * back. A static-only class.
 */
class DataPage final {
public:
   DataPage() = delete;

   /// The page's document.
   static String document();

   /// The page's style sheet: the views' colours.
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

#endif // COM_EXAMPLE_UI_DECLARATIVE_DATAPAGE_HPP
