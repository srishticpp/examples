// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: every way to ask a reader for a date, on one screen.
//
// Two controls answer that question. CalendarView is a month laid open --
// what a reader who wants to see the shape of a month needs. DateTimePicker
// is a field that drops one: what a form needs, because a form has other
// fields under it. The picker can be asked for a day, a day and a clock, or a
// day, a clock and a zone; it can be expanded in place instead of dropping;
// and a form usually wants more than one of them, which is what the bottom
// half of this window is.
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/SimpleDateFormat.hpp"
#include "com/srishticpp/time/TimeZone.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief Every way to ask a reader for a date, on one screen. */
class CalendarDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Calendars and date fields"_s);

      shell->setSubtitle("CalendarView, and every shape of DateTimePicker"_s);

      SafePointer<Row> body = SafePointer<Row>::create(20.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(calendars(shell));
      body->addChild(fields(shell));
      shell->setContent(body);
      shell->setStatusText("Pick a day, or apply a picker, and this line says what "
                           "the control now holds"_s);
      // Two months and six fields need more than the default window: a
      // demo that has to be scrolled to be seen is not showing them on
      // one screen.
      shell->setCentredBounds(1000.0_sd, 820.0_sd);
      shell->open();
   }

private:
   /** @brief The month laid open, on its own and beside a second one. */
   static SafePointer<Component> calendars(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> column = SafePointer<Column>::create(10.0_sd);

      column->addChild(heading("CalendarView"_s));
      column->addChild(note("A month a reader can see. Picking a day reports it."_s));

      SafePointer<CalendarView> today = SafePointer<CalendarView>::create();

      today->setDate(Date::now());
      report(shell, today, "Calendar"_s);
      column->addChild(today);

      // A second one showing a month nobody is standing in: showMonth moves
      // the view without choosing a day in it, which is how a calendar opens
      // on the month a booking is for rather than on this one.
      column->addChild(heading("A month, unpicked"_s));
      column->addChild(note("showMonth turns the page; the day is still whatever "
                            "was set."_s));

      SafePointer<CalendarView> ahead = SafePointer<CalendarView>::create();

      ahead->setDate(Date::now());
      ahead->showMonth(Date::now().getYear(), 12_si);
      report(shell, ahead, "December"_s);
      column->addChild(ahead);
      return(column);
   }

   /** @brief The field that drops a month, in each of its shapes. */
   static SafePointer<Component> fields(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> column = SafePointer<Column>::create(10.0_sd);

      column->addChild(heading("DateTimePicker"_s));

      // Day, clock and zone: everything the control can ask for.
      column->addChild(note("Day, time and zone -- the whole control"_s));
      column->addChild(picker(shell, "Full"_s, true, true));

      // A day alone. The clock the value carries is left as it was, which is
      // what a birthday or a delivery date wants.
      column->addChild(note("Day only -- setTimeShown(false)"_s));
      column->addChild(picker(shell, "Day"_s, false, false));

      // A time, in one fixed zone: the dropdown goes and the value keeps the
      // zone it already had.
      column->addChild(note("Day and time, one zone -- setZoneShown(false)"_s));
      column->addChild(picker(shell, "Local"_s, true, false));

      // Opened by the application rather than by the reader: setExpanded is
      // what a form calls when the date is the next thing to fill in.
      column->addChild(note("Opened from code -- setExpanded(true)"_s));

      SafePointer<DateTimePicker> opened = SafePointer<DateTimePicker>::create();

      opened->setValue(Date::now());
      report(shell, opened, "Opened"_s);

      SafePointer<Button> open = SafePointer<Button>::create("Open the calendar"_s);

      (void)open->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([opened](SafePointer<Event>) mutable {
            opened->setExpanded(true);
         }));
      column->addChild(labelled("Opened"_s, opened));
      column->addChild(open);

      // Two of them, which is what a form actually has: a term is a start and
      // an end, and neither means anything without the other. Nothing in the
      // control ties them -- a picker holds one moment and knows nothing of
      // any other -- so the form ties them, which is where a rule like this
      // belongs: the end never stands before the start, whichever of the two
      // was just moved.
      column->addChild(heading("A term: an end that cannot precede its start"_s));
      column->addChild(note("Move either one past the other and watch it give way"_s));

      SafePointer<DateTimePicker> from  = SafePointer<DateTimePicker>::create();
      SafePointer<DateTimePicker> until = SafePointer<DateTimePicker>::create();

      from->setValue(Date::now());
      from->setZoneShown(false);
      until->setValue(Date::now().addMonths(1_si));
      until->setZoneShown(false);
      keepInOrder(shell, from, until);
      column->addChild(labelled("Valid from"_s, from));
      column->addChild(labelled("Valid until"_s, until));
      return(column);
   }

   /**
    * @brief Holds a term in order: an end that would precede its start gives way.
    *
    * @details The rule belongs here rather than in the control: a picker holds
    * one moment and knows nothing of any other, so the pair is only a pair to
    * the form that owns both. Correcting one of them is itself a set, and a
    * set says nothing -- a picker reports the reader's own applies and not the
    * form's corrections -- so the two cannot end up answering each other.
    */
   static void keepInOrder(SafePointer<SrishtiWindow> shell,
                           SafePointer<DateTimePicker> from,
                           SafePointer<DateTimePicker> until) {
      const Function<void(SafePointer<Event>)> hold(
         [shell, from, until](SafePointer<Event>) mutable {
         const Date start = from->value();
         const Date end   = until->value();
         String said;

         if (!start.isNull() && !end.isNull() && start.compareTo(end) > 0_si) {
            // Whichever was moved, it is the end that gives way: a term
            // starts where it was told to start.
            until->setValue(start);
            said = "  (the end followed the start)"_s;
         }
         shell->setStatusText(String::format(
                                 "Term: {}  ->  {}{}"_s,
                                 written(from->value()), written(until->value()), said));
            });

      (void)from->addEventListener(EventType::VALUE_CHANGED, hold);
      (void)until->addEventListener(EventType::VALUE_CHANGED, hold);
   }

   static SafePointer<Component> picker(SafePointer<SrishtiWindow> shell, const String& name,
                                        sbool time, sbool zone) {
      SafePointer<DateTimePicker> control = SafePointer<DateTimePicker>::create();

      control->setValue(Date::now());
      control->setTimeShown(time);
      control->setZoneShown(zone);
      report(shell, control, name);
      return(labelled(name, control));
   }

   /** @brief Whatever the control now holds, in the window's status bar. */
   static void report(SafePointer<SrishtiWindow> shell, SafePointer<CalendarView> calendar,
                      const String& name) {
      auto onDate = Function<void(SafePointer<Event>)>([shell, calendar, name](SafePointer<Event>) mutable {
            shell->setStatusText(name + ": "_s + written(calendar->date()));
         });

      (void)calendar->addEventListener(EventType::VALUE_CHANGED, onDate);
   }

   static void report(SafePointer<SrishtiWindow> shell, SafePointer<DateTimePicker> control,
                      const String& name) {
      auto onValue = Function<void(SafePointer<Event>)>([shell, control, name](SafePointer<Event>) mutable {
            shell->setStatusText(name + ": "_s + written(control->value()));
         });

      (void)control->addEventListener(EventType::VALUE_CHANGED, onValue);
   }

   static String written(const Date& moment) {
      if (moment.isNull()) {
         return("nothing"_s);
      }
      return(SimpleDateFormat("yyyy-MM-dd HH:mm:ss"_s).format(moment) +
             " "_s + moment.getTimeZone().getID());
   }

   static SafePointer<Component> labelled(const String& name, SafePointer<Component> control) {
      SafePointer<Row>   row     = SafePointer<Row>::create(10.0_sd);
      SafePointer<Label> caption = SafePointer<Label>::create(name);

      caption->setLayoutParameters(caption->layoutParameters().withAlignment(
                                      LayoutParameters::Alignment::START,
                                      LayoutParameters::Alignment::CENTER));
      row->addChild(caption);
      // Grown, or a field shortens its own value to fit a width nobody chose.
      control->setLayoutParameters(control->layoutParameters().withGrow(1.0_sd));
      row->addChild(control);
      return(row);
   }

   static SafePointer<Component> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   static SafePointer<Component> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::CalendarDemo)
