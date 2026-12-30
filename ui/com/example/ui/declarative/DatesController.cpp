// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DatesController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's dates page controller: the moment and the range the pickers and calendars
 *              bind to.
 */

#include "com/example/ui/declarative/DatesController.hpp"
#include "com/example/ui/declarative/DatesPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/time/TimeZone.hpp"
#include "com/srishticpp/ui/control/CalendarView.hpp"
#include "com/srishticpp/ui/control/DateRangePicker.hpp"
#include "com/srishticpp/ui/control/DateTimePicker.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::time::TimeZone;
using com::srishticpp::ui::control::CalendarView;
using com::srishticpp::ui::control::DateRangePicker;
using com::srishticpp::ui::control::DateTimePicker;

namespace {
Date initialDue() {
   return(Date::of(2026_si, 8_si, 21_si, 9_si, 30_si, TimeZone::utc()));
}

DateRange initialPeriod() {
   return(DateRange::parse("2026-08-03/2026-08-09"_s));
}
} // namespace

struct DatesController::Data {
   Property<Date>      dDue { initialDue() };
   Property<DateRange> dPeriod { initialPeriod() };
};

DatesController::DatesController() : PlaygroundBench(DatesPage::styleSheet()), mData(SafePointer<Data>::create()) {
}

Property<Date> DatesController::dueProperty() {
   return(mData->dDue);
}

Property<DateRange> DatesController::periodProperty() {
   return(mData->dPeriod);
}

void DatesController::changeValues() {
   Data& data = mData.get();

   data.dDue.set(data.dDue.get().addDays(7_si));
   data.dPeriod.set(DateRange::of(data.dPeriod.get().start().addDays(7_si), data.dPeriod.get().end().addDays(14_si)));
   append("Values changed from code: every bound date control follows"_s);
}

void DatesController::record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) {
   // A control bound to a source is put back by putting the source back; the rest are put back one by one.
   SafePointer<DateTimePicker>  moment = Class::tryCast<DateTimePicker>(component);
   SafePointer<DateRangePicker> range  = Class::tryCast<DateRangePicker>(component);
   SafePointer<CalendarView>    month  = Class::tryCast<CalendarView>(component);

   if (moment && !moment->valueProperty().isBound()) {
      const Date value = moment->value();

      out.add(Function<void()>([moment, value]() mutable {
            moment->setExpanded(false);
            moment->setValue(value);
         }));
   } else if (range && !range->valueProperty().isBound()) {
      const DateRange value = range->value();

      out.add(Function<void()>([range, value]() mutable {
            range->setExpanded(false);
            range->setValue(value);
         }));
   } else if (month && !month->dateProperty().isBound() && !month->selectedRangeProperty().isBound()) {
      const Date      day   = month->date();
      const DateRange whole = month->selectedRange();

      out.add(Function<void()>([month, day, whole]() mutable {
            month->setDate(day);
            month->setSelectedRange(whole);
         }));
   }
}

void DatesController::resetValues() {
   mData->dDue.set(initialDue());
   mData->dPeriod.set(initialPeriod());
}
} // namespace com::example::ui::declarative
