// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: FeedbackPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's feedback pages: documents, style sheet, registrations and window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_FEEDBACKPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_FEEDBACKPAGE_HPP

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
 * Every status and feedback control declared in markup in each state: as made, bound one way to the controller,
 * disabled, styled, and styled while disabled. The status page holds avatars, badges, progress bars, displays,
 * spinners and skeletons; the notices page banners, toasts and empty states. The bar moves the bound values from code,
 * switches the page's direction, the theme, the style sheet and the enabled state, and Reset puts everything back. A
 * static-only class.
 */
class FeedbackPage final {
public:
   FeedbackPage() = delete;

   /// The status page's document: the bar, the matrix and the event log in a SrishtiWindow.
   static String document();

   /// The notices page's document: the same bar and event log around the banners, toasts and empty states. A page of
   /// their own, since all nine controls in five states are taller than a laptop's screen.
   static String noticesDocument();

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

#endif // COM_EXAMPLE_UI_DECLARATIVE_FEEDBACKPAGE_HPP
