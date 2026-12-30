// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DatesPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's dates page: document, style sheet, registrations and window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_DATESPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_DATESPAGE_HPP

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
 * Every date control -- `DateTimePicker` (a moment, a day alone, a time alone), `DateRangePicker` and `CalendarView`
 * (a day, and a range) -- declared in markup in each state: as made, bound both ways, disabled, bound one way
 * (read-only), styled, and styled while disabled. The bar moves the bound values from code, switches the page's
 * direction, the theme, the style sheet and the enabled state, and Reset puts everything back. A static-only class.
 */
class DatesPage final {
public:
   DatesPage() = delete;

   /// The pickers' document: the bar, the matrix of date and time and range pickers, and the event log.
   static String document();

   /// The calendars' document: the same bar and event log around the calendars. A page of their own, since five
   /// months and the pickers together are taller than a laptop's screen.
   static String calendarDocument();

   /// The page's style sheet: the Styled columns' colours.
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

#endif // COM_EXAMPLE_UI_DECLARATIVE_DATESPAGE_HPP
