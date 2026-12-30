// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: InputsPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's inputs page: document, style sheet, registrations and window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_INPUTSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_INPUTSPAGE_HPP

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
 * Every text and numeric input -- `TextField`, `TextArea`, `PasswordField`, `SearchField`, `NumericField`,
 * `ShortcutField`, `Slider`, `RangeSlider`, `Dial`, `RatingControl`, `ScrollBar` and `ColorSwatch` -- declared in
 * markup in each state: as made, bound both ways, disabled, bound one way (read-only), styled, and styled while
 * disabled; with the validators and the shared undo stack a document defines. The bar changes the bound values from
 * code, switches the page's direction, the theme, the style sheet and the enabled state, and Reset puts everything
 * back. A static-only class.
 */
class InputsPage final {
public:
   InputsPage() = delete;

   /// The document: the bar, the matrix and the event log in a SrishtiWindow.
   static String document();

   /// The page's style sheet: the Styled columns' colours.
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

#endif // COM_EXAMPLE_UI_DECLARATIVE_INPUTSPAGE_HPP
