// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DatesController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's dates page controller: the moment and the range the pickers and calendars
 *              bind to.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_DATESCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_DATESCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/ui/control/DateRange.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using com::srishticpp::time::Date;
using com::srishticpp::ui::control::DateRange;
/// @endcond

/**
 * The dates page's controller: the moment `due` and the range `period` the page's pickers and calendars bind to, both
 * ways in one column and one way in another, and the bar's Change values from code. The rest of the bar, the log and
 * Reset are the bench's.
 */
class DatesController : public PlaygroundBench {
public:
   DatesController();

   /// Binding source `due`: date and time pickers and a calendar's day.
   Property<Date> dueProperty();

   /// Binding source `period`: a range picker's range and a calendar's range.
   Property<DateRange> periodProperty();

   /// Moves both sources from code, so every control bound to them follows.
   void changeValues();

protected:
   void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) override;
   void resetValues() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_DATESCONTROLLER_HPP
