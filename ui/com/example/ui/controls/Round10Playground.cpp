// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for round 10.
//
// Pickers: a full DateTimePicker, a date-only one, a time-only one -- a clock in place of a calendar, Now in place of
// Today -- a DateRangePicker with its presets, and a CalendarView in range selection on its own: click one day and
// another, drag from one to another, or hold Shift to stretch the range. The boxes disable them all, put the range
// picker's presets away, and turn the calendar's range selection off.
//
// Accordion: five sections of a settings sidebar, one open at a time. The boxes let sections open independently and
// keep one always open; Up and Down walk the headers from the keyboard.
//
// Tooltips: rest the pointer on each button. Plain text after the application's delay; a rich tooltip with a title
// and its own short delay; one holding a key shortcut; one that goes after two seconds; and an interactive one whose
// link button can be clicked -- move the pointer into it.
//
// "Right to left" mirrors every page, its popups and tooltips: the calendar's week then runs from the right edge.
//
// Every change writes what it did to the log at the bottom, and Reset puts each page back.

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/time/TimeZone.hpp"
#include "com/srishticpp/ui/Tooltip.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/control/Accordion.hpp"
#include "com/srishticpp/ui/control/DateRangePicker.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using com::srishticpp::time::Date;
using com::srishticpp::time::Duration;
using com::srishticpp::time::TimeZone;

namespace com::example::ui::controls {

class Round10Playground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Round 10 playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();

      shell->setSubtitle("Date and time pickers, date ranges, an accordion and rich tooltips"_s);
      log->setMaximumLines(500_si);
      const Array<Tab> tabs = Array<Tab>::of(Tab("pickers"_s, "Pickers"_s, pickersPane(log)),
                                             Tab("accordion"_s, "Accordion"_s, accordionPane(log)),
                                             Tab("tooltips"_s, "Tooltips"_s, tooltipsPane(log)));
      SafePointer<TabView>     pages = SafePointer<TabView>::create(tabs);
      SafePointer<SplitLayout> body  = SafePointer<SplitLayout>::create(Orientation::VERTICAL, 8.0_sd);

      // Every page, its popups and tooltips with it, read right to left: the calendar's week from the right edge.
      SafePointer<CheckBox> mirror = box("Right to left"_s, Function<void(sbool)>([pages, log](sbool on) mutable {
            pages->setLayoutDirection(on ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::INHERIT);
            log->append(on ? "Right to left"_s : "Left to right"_s);
         }));
      SafePointer<Column> top = SafePointer<Column>::create(8.0_sd);

      pages->setLayoutParameters(pages->layoutParameters().withGrow(1.0_sd));
      top->addChild(SafePointer<Component>(mirror));
      top->addChild(SafePointer<Component>(pages));
      top->setLayoutParameters(top->layoutParameters().withSplitWeight(3.0_sd));
      log->setLayoutParameters(log->layoutParameters().withSplitWeight(1.0_sd));
      body->setResizable(true);
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(top));
      body->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1100.0_sd, 780.0_sd);
      (void)shell->open();
   }

private:
   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }

   static SafePointer<Button> button(const String& text, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(text);

      (void)made->addEventListener(EventType::ACTION, onEvent(action));
      return(made);
   }

   static SafePointer<CheckBox> box(const String& text, Function<void(sbool)> changed) {
      SafePointer<CheckBox> made = SafePointer<CheckBox>::create(text);
      WeakPointer<CheckBox> weak = WeakPointer<CheckBox>::tryFromSharedObject(made.get());

      (void)made->addEventListener(EventType::ACTION, onEvent(Function<void()>([weak, changed]() mutable {
            SafePointer<CheckBox> held = weak.lock();

            if (held) {
               changed.apply(held->isSelected());
            }
         })));
      return(made);
   }

   /** Writes every VALUE_CHANGED @p source dispatches to @p log, under @p name. */
   static void logChanges(SafePointer<Component> source, const String& name, SafePointer<LogView> log) {
      (void)source->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                        [name, log](SafePointer<Event> happened) mutable {
            const ValueEvent *value = Class::tryCast<ValueEvent>(happened.getPointer());

            if (value != null && happened->target().getPointer() == happened->currentTarget().getPointer()) {
               log->append(String::format("{}: \"{}\" -> \"{}\""_s, name, value->oldValue(), value->newValue()));
            }
         }));
   }

   /** The moment every picker starts on: 21 August 2026, 9:30 in this machine's zone. */
   static Date start() {
      return(Date::of(2026_si, 8_si, 21_si, 9_si, TimeZone::getDefault()).withMinutes(30_si));
   }

   static SafePointer<Component> pickersPane(SafePointer<LogView> log) {
      SafePointer<FormLayout>      form     = SafePointer<FormLayout>::create();
      SafePointer<DateTimePicker>  full     = SafePointer<DateTimePicker>::create();
      SafePointer<DateTimePicker>  dateOnly = SafePointer<DateTimePicker>::create();
      SafePointer<DateTimePicker>  timeOnly = SafePointer<DateTimePicker>::create();
      SafePointer<DateRangePicker> range    = SafePointer<DateRangePicker>::create();
      SafePointer<CalendarView>    calendar = SafePointer<CalendarView>::create();

      dateOnly->setTimeShown(false);
      timeOnly->setDateShown(false);
      calendar->setRangeSelection(true);
      logChanges(full, "Date and time"_s, log);
      logChanges(dateOnly, "Date"_s, log);
      logChanges(timeOnly, "Time"_s, log);
      logChanges(range, "Range"_s, log);
      logChanges(calendar, "Calendar range"_s, log);

      const Function<void()> reset([full, dateOnly, timeOnly, range, calendar, log]() mutable {
                                   full->setValue(start());
                                   dateOnly->setValue(start());
                                   timeOnly->setValue(start());
                                   range->setRange(start().addDays(-6_si), start());
                                   calendar->setRange(start().addDays(-3_si), start().addDays(3_si));
                                   log->append("Pickers reset"_s);
            });
      Function<void()> first = reset;

      first.apply();
      // Wrapped, so a phone takes the boxes on two lines rather than cutting the last off at its edge.
      SafePointer<WrapLayout> boxes = SafePointer<WrapLayout>::create(16.0_sd, 8.0_sd);

      boxes->addChild(box("Disable all"_s, Function<void(sbool)>([full, dateOnly, timeOnly, range, calendar,
                                                                  log](sbool on) mutable {
            const Array<SafePointer<Component> > all0 = Array<SafePointer<Component> >::of(
               SafePointer<Component>(full), SafePointer<Component>(dateOnly), SafePointer<Component>(timeOnly), SafePointer<Component>(range), SafePointer<Component>(calendar));

            for (sint i = 0_si; i < all0.length(); ++i) {
               SafePointer<Component> each = all0[i];

               each->setEnabled(!on);
            }
            log->append(on ? "Pickers disabled"_s : "Pickers enabled"_s);
         })));
      boxes->addChild(box("Hide range presets"_s, Function<void(sbool)>([range, log](sbool on) mutable {
            range->setPresetsShown(!on);
            log->append(on ? "Range presets hidden"_s : "Range presets shown"_s);
         })));
      boxes->addChild(box("Single days on the calendar"_s, Function<void(sbool)>([calendar, log](sbool on) mutable {
            calendar->setRangeSelection(!on);
            log->append(on ? "Calendar picks single days"_s : "Calendar picks ranges"_s);
         })));
      boxes->addChild(button("Reset"_s, reset));
      form->addRow("Date and time"_s, SafePointer<Component>(full));
      form->addRow("Date only"_s, SafePointer<Component>(dateOnly));
      form->addRow("Time only"_s, SafePointer<Component>(timeOnly));
      form->addRow("Date range"_s, SafePointer<Component>(range));
      form->addRow("Calendar range"_s, SafePointer<Component>(calendar));
      SafePointer<Column> pane = SafePointer<Column>::create(12.0_sd);

      pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
      pane->addChild(boxes);
      pane->addChild(form);
      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(pane));

      // Down only: given a sideways scroll, the page grew wider than a phone and a tap on its edge slid it
      // sideways, cutting the names off at the left.
      scroller->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      return(SafePointer<Component>(scroller));
   }

   static SafePointer<Component> accordionPane(SafePointer<LogView> log) {
      SafePointer<Accordion> accordion = SafePointer<Accordion>::create();
      const Array<String>    titles    = Array<String>::of("General"_s, "Appearance"_s, "Network"_s, "Privacy"_s,
                                                           "Advanced"_s);

      for (sint i = 0_si; i < titles.length(); ++i) {
         SafePointer<Column> page = SafePointer<Column>::create(6.0_sd);

         page->addChild(SafePointer<Label>::create(String::format("The {} settings."_s, titles[i])));
         page->addChild(SafePointer<CheckBox>::create(String::format("Enable {} option A"_s, titles[i])));
         page->addChild(SafePointer<CheckBox>::create(String::format("Enable {} option B"_s, titles[i])));
         SafePointer<Button> apply = SafePointer<Button>::create(String::format("Apply {}"_s, titles[i]));

         // At its own width, at the start: stretched across the page it read as a bar rather than a button.
         apply->setLayoutParameters(apply->layoutParameters().withAlignment(LayoutParameters::Alignment::START,
                                                                            LayoutParameters::Alignment::CENTER));
         page->addChild(apply);
         SafePointer<ExpansionPanel> panel = accordion->addSection(titles[i], SafePointer<Component>(page));
         const String title = titles[i];

         // Each section's own opening and closing: the accordion's VALUE_CHANGED follows only the first open
         // section, so with sections opening independently a second one opened unlogged.
         (void)panel->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                          [title, log](SafePointer<Event> happened) mutable {
               const ActionEvent *action = Class::tryCast<ActionEvent>(happened.getPointer());

               // The panel's own action only: a check box inside it bubbles its ACTION up here too, and was logged
               // as the section closing while the section stayed open.
               if (action != null && happened->target().getPointer() == happened->currentTarget().getPointer()) {
                  log->append(String::format("{} {}"_s, title, action->commandId().equals("panel.expanded"_s) ?
                                             "opened"_s : "closed"_s));
               }
            }));
         if (i == 2_si) {
            panel->setTrailingText("3 changes"_s);
         }
      }
      logChanges(accordion, "Open section"_s, log);
      SafePointer<CheckBox> independent = box("Sections open independently"_s, Function<void(sbool)>(
                                                 [accordion, log](sbool on) mutable {
            accordion->setExclusive(!on);
            log->append(on ? "Accordion not exclusive"_s : "Accordion exclusive"_s);
         }));
      SafePointer<CheckBox> keepOne = box("Keep one open"_s, Function<void(sbool)>([accordion, log](sbool on) mutable {
            accordion->setCollapsible(!on);
            log->append(on ? "Accordion keeps one open"_s : "Accordion may close all"_s);
         }));
      SafePointer<CheckBox> disable = box("Disable"_s, Function<void(sbool)>([accordion, log](sbool on) mutable {
            accordion->setEnabled(!on);
            log->append(on ? "Accordion disabled"_s : "Accordion enabled"_s);
         }));
      // Wrapped, so a phone takes the boxes on two lines rather than cutting the last off at its edge.
      SafePointer<WrapLayout> boxes = SafePointer<WrapLayout>::create(16.0_sd, 8.0_sd);

      boxes->addChild(independent);
      boxes->addChild(keepOne);
      boxes->addChild(disable);
      boxes->addChild(button("Reset"_s, Function<void()>([accordion, independent, keepOne, disable, log]() mutable {
            independent->setSelected(false);
            keepOne->setSelected(false);
            disable->setSelected(false);
            accordion->setExclusive(true);
            accordion->setCollapsible(true);
            accordion->setEnabled(true);
            accordion->setExpandedIndex(0_si);
            log->append("Accordion reset"_s);
         })));
      accordion->setExpandedIndex(0_si);
      SafePointer<Column> pane = SafePointer<Column>::create(12.0_sd);

      pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
      pane->addChild(boxes);
      pane->addChild(accordion);
      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(pane));

      // Down only: given a sideways scroll, the page grew wider than a phone and a tap on its edge slid it
      // sideways, cutting the names off at the left.
      scroller->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      return(SafePointer<Component>(scroller));
   }

   static SafePointer<Component> tooltipsPane(SafePointer<LogView> log) {
      SafePointer<Button> plain = button("Plain"_s, Function<void()>([log]() mutable {
            log->append("Plain pressed"_s);
         }));
      SafePointer<Button> titled = button("Save"_s, Function<void()>([log]() mutable {
            log->append("Save pressed"_s);
         }));
      SafePointer<Button> shortcut = button("Open"_s, Function<void()>([log]() mutable {
            log->append("Open pressed"_s);
         }));
      SafePointer<Button> passing = button("Copied"_s, Function<void()>([log]() mutable {
            log->append("Copied pressed"_s);
         }));
      SafePointer<Button> interactive = button("Sync"_s, Function<void()>([log]() mutable {
            log->append("Sync pressed"_s);
         }));
      SafePointer<Label>  key   = SafePointer<Label>::create("Ctrl+O"_s);
      SafePointer<Button> guide = button("Read the sync guide"_s, Function<void()>([log]() mutable {
            log->append("The link inside the tooltip was clicked"_s);
         }));

      key->setSecondary(true);
      plain->setTooltip("Plain text, after the application's delay"_s);
      titled->setRichTooltip(Tooltip::of("Writes the document to disk, replacing the copy there. Earlier versions "
                                         "stay in the history."_s).withTitle("Save"_s)
                             .withShowDelay(Duration::ofMillis(250_sl)));
      shortcut->setRichTooltip(Tooltip::of("Opens a file from this computer."_s).withTitle("Open"_s)
                               .withContent(SafePointer<Component>(key)));
      passing->setRichTooltip(Tooltip::of("Goes after two seconds on its own."_s)
                              .withShowDelay(Duration::ofMillis(0_sl)).withHideDelay(Duration::ofSeconds(2_sl)));
      interactive->setRichTooltip(Tooltip::of("Keeps this folder the same on every device you sign in to. Move the "
                                              "pointer here to use the button below."_s).withTitle("Sync"_s)
                                  .withContent(SafePointer<Component>(guide)).withInteractive(true));
      SafePointer<Row> row = SafePointer<Row>::create(16.0_sd);

      const Array<SafePointer<Component> > all1 = Array<SafePointer<Component> >::of(
         SafePointer<Component>(plain), SafePointer<Component>(titled), SafePointer<Component>(shortcut), SafePointer<Component>(passing), SafePointer<Component>(interactive));

      for (sint i = 0_si; i < all1.length(); ++i) {
         SafePointer<Component> each = all1[i];

         row->addChild(each);
      }
      SafePointer<Column> pane = SafePointer<Column>::create(12.0_sd);

      pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
      pane->addChild(SafePointer<Label>::create("Rest the pointer on each button."_s));
      pane->addChild(row);
      return(pane);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::Round10Playground)
