// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a panel that belongs to a control rather than to the window.
//
// A menu is a list of commands; a dialog stops everything and waits. A Popover
// is neither: a panel of whatever an application likes, floating beside the
// control it belongs to, dismissed by a press outside it or by Escape. It is
// what a details panel, a filter, or a small form wants -- the reader stays
// where they are, and nothing else moves to make room.
//
// The four placements are a preference, not a promise: the button at the
// bottom of this window asks for a panel below it and gets one above, because
// half a panel outside the window is worse than one on the wrong side.
#include "com/example/ui/dialogs/PopoverParts.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::dialogs {

/** @brief Opens popovers in each placement, one of them a live filter form. */
class PopoverDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Popovers"_s);

      shell->setSubtitle("Panels that belong to a control, not to the window"_s);

      PopoverParts parts;

      parts.setSince(SafePointer<NumericField>::create(7.0_sd));
      parts.setFailed(SafePointer<Switch>::create("Failed runs only"_s));
      parts.setNamed(SafePointer<SearchField>::create());
      parts.setSummary(note(String::EMPTY));
      parts.getSince()->setRange(1.0_sd, 365.0_sd);
      parts.getNamed()->setPlaceholder("Name contains..."_s);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(note("Each button opens a panel beside itself. Press outside "
                          "one, or press Escape, to send it away."_s));
      body->addChild(placements(parts));
      body->addChild(filterRow(parts));
      body->addChild(SafePointer<Component>(parts.getSummary()));

      SafePointer<Component> filler = SafePointer<Component>(note(String::EMPTY));

      filler->setLayoutParameters(filler->layoutParameters().withGrow(1.0_sd));
      body->addChild(filler);
      body->addChild(bottomRow());
      describe(parts);
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("A popover holds the keyboard and hands it on: type "
                           "into the filter, and Escape closes it"_s);
      shell->setCentredBounds(860.0_sd, 560.0_sd);
      shell->open();
   }

private:
   /** @brief One button for each side a panel can open on. */
   static SafePointer<Component> placements(PopoverParts) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      row->addChild(opener("Below"_s, PopoverPlacement::BELOW));
      row->addChild(opener("Above"_s, PopoverPlacement::ABOVE));
      row->addChild(opener("After"_s, PopoverPlacement::AFTER));
      row->addChild(opener("Before"_s, PopoverPlacement::BEFORE));
      return(SafePointer<Component>(row));
   }

   /** @brief The panel with fields in it, which is the harder case. */
   static SafePointer<Component> filterRow(PopoverParts parts) {
      SafePointer<Row>    row    = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> filter = SafePointer<Button>::create("Filter..."_s);

      (void)filter->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([parts, filter](SafePointer<Event>) mutable {
            if (!parts.getFilter()) {
               parts.setFilter(SafePointer<Popover>::create(filterPanel(parts)));
               parts.getFilter()->setMaximumWidth(320.0_sd);
            }
            parts.getFilter()->showAt(SafePointer<Component>(filter), PopoverPlacement::BELOW);
         }));
      row->addChild(SafePointer<Component>(filter));
      row->addChild(note("A panel of fields: typing in it works, and Apply closes "
                         "it."_s));
      return(SafePointer<Component>(row));
   }

   /** @brief What the filter panel holds. */
   static SafePointer<Component> filterPanel(PopoverParts parts) {
      SafePointer<Column> column = SafePointer<Column>::create(10.0_sd);
      SafePointer<Label>  title  = SafePointer<Label>::create("Filter runs"_s);

      title->setHeading(true);
      column->addChild(SafePointer<Component>(title));

      SafePointer<Row> since = SafePointer<Row>::create(8.0_sd);

      since->addChild(SafePointer<Component>(SafePointer<Label>::create("Days"_s)));
      since->addChild(SafePointer<Component>(parts.getSince()));
      column->addChild(SafePointer<Component>(since));
      column->addChild(SafePointer<Component>(parts.getNamed()));
      column->addChild(SafePointer<Component>(parts.getFailed()));

      SafePointer<Button> apply = SafePointer<Button>::create("Apply"_s);

      apply->setPrimary(true);
      (void)apply->addEventListener(EventType::ACTION,
                                    Function<void(SafePointer<Event>)>([parts](SafePointer<Event>) mutable {
            describe(parts);
            parts.getFilter()->hide();
         }));
      column->addChild(SafePointer<Component>(apply));
      return(SafePointer<Component>(column));
   }

   /** @brief The button with no room under it, to show the panel turn over. */
   static SafePointer<Component> bottomRow() {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      row->addChild(opener("Below, with no room below"_s, PopoverPlacement::BELOW));
      row->addChild(note("Asked for below; opens above, because there is no room"_s));
      return(SafePointer<Component>(row));
   }

   static SafePointer<Component> opener(const String& label, PopoverPlacement placement) {
      SafePointer<Button>  button  = SafePointer<Button>::create(label);
      SafePointer<Popover> popover = SafePointer<Popover>::create(details());

      popover->setMaximumWidth(300.0_sd);
      (void)button->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([button, popover, placement](
                                                                           SafePointer<Event>) mutable {
            popover->showAt(SafePointer<Component>(button), placement);
         }));
      return(SafePointer<Component>(button));
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief What the filter panel currently says, in one line. */
   static void describe(PopoverParts parts) {
      const String named  = parts.getNamed()->text().trim();
      const String result = parts.getFailed()->isSelected() ? ", failed only"_s : ", any result"_s;
      const String like   = named.isEmpty() ? String::EMPTY : String::format(", named like \"{}\""_s, named);

      parts.getSummary()->setText(String::format(
                                     "Showing runs from the last {} days{}{}"_s,
                                     static_cast<sint>(parts.getSince()->value()), result, like));
   }

   /** @brief A panel of plain text: what a details popover usually is. */
   static SafePointer<Component> details() {
      SafePointer<Column> column = SafePointer<Column>::create(6.0_sd);
      SafePointer<Label>  title  = SafePointer<Label>::create("build-01.example.com"_s);

      title->setHeading(true);
      column->addChild(SafePointer<Component>(title));
      column->addChild(note("Connected since 09:14, over TLS 1.3"_s));
      column->addChild(note("42 tools, 3 resources, 1 prompt"_s));
      column->addChild(note("Last call: tools/list, 22 ms"_s));
      return(SafePointer<Component>(column));
   }
};
} // namespace com::example::ui::dialogs

SRISHTI_UI_MAIN(com::example::ui::dialogs::PopoverDemo)
