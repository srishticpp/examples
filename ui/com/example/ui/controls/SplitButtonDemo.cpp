// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: one button for the usual thing, and the rest behind a chevron.
//
// "Sign", with "Sign and export" and "Sign a copy" behind it. A split button
// is what a toolbar wants when one action is the one nearly always taken and
// the others are worth having but not worth a button each.
//
// The two halves are two gestures: pressing the main half activates it, and
// pressing the chevron opens the menu under the whole control and reports
// nothing -- opening a menu is not choosing anything.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief One button for the usual thing, and the rest behind a chevron. */
class SplitButtonDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Split buttons"_s);

      shell->setSubtitle("The usual action, and the others behind a chevron"_s);

      SafePointer<Label>  line = note("Nothing chosen yet"_s);
      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(note("Press the left half to take the usual action; press "
                          "the chevron for the rest."_s));

      SafePointer<Row> row = SafePointer<Row>::create(10.0_sd);

      row->addChild(signing(line));
      row->addChild(exporting(line));
      row->addChild(unmenued(line));
      body->addChild(SafePointer<Component>(row));
      body->addChild(SafePointer<Component>(line));

      SafePointer<Component> filler = SafePointer<Component>(note(String::EMPTY));

      filler->setLayoutParameters(filler->layoutParameters().withGrow(1.0_sd));
      body->addChild(filler);
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("A menu opens under the whole control, not under the "
                           "chevron"_s);
      shell->setCentredBounds(760.0_sd, 460.0_sd);
      shell->open();
   }

private:
   /** @brief The usual case: one action, three ways to take it. */
   static SafePointer<Component> signing(SafePointer<Label> line) {
      SafePointer<SplitButton> split = SafePointer<SplitButton>::create("Sign"_s);
      SafePointer<Menu>        more  = SafePointer<Menu>::create();

      more->addItem(item(line, "Sign and export"_s, "demo.signExport"_s));
      more->addItem(item(line, "Sign a copy"_s, "demo.signCopy"_s));
      more->addItem(item(line, "Sign without a timestamp"_s, "demo.signBare"_s));
      split->setMenu(more);
      (void)split->addEventListener(EventType::ACTION,
                                    Function<void(SafePointer<Event>)>([line](SafePointer<Event>) mutable {
            said(line, "Sign -- the main half"_s);
         }));
      return(SafePointer<Component>(split));
   }

   /** @brief The same shape with a different word in it. */
   static SafePointer<Component> exporting(SafePointer<Label> line) {
      SafePointer<SplitButton> split = SafePointer<SplitButton>::create("Export"_s);
      SafePointer<Menu>        more  = SafePointer<Menu>::create();

      more->addItem(item(line, "Export as JSON"_s, "demo.exportJson"_s));
      more->addItem(item(line, "Export as CSV"_s, "demo.exportCsv"_s));
      split->setMenu(more);
      (void)split->addEventListener(EventType::ACTION,
                                    Function<void(SafePointer<Event>)>([line](SafePointer<Event>) mutable {
            said(line, "Export -- the main half"_s);
         }));
      return(SafePointer<Component>(split));
   }

   /** @brief With no menu the chevron is still there, and does nothing. */
   static SafePointer<Component> unmenued(SafePointer<Label> line) {
      SafePointer<SplitButton> split = SafePointer<SplitButton>::create("Verify"_s);

      (void)split->addEventListener(EventType::ACTION,
                                    Function<void(SafePointer<Event>)>([line](SafePointer<Event>) mutable {
            said(line, "Verify -- no menu behind this one"_s);
         }));
      return(SafePointer<Component>(split));
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief Says what was last chosen, whichever half or item chose it. */
   static void said(SafePointer<Label> line, const String& what) {
      line->setText(what);
   }

   /** @brief One menu item bound to a command that reports itself. */
   static SafePointer<MenuItem> item(SafePointer<Label> line, const String& text, const String& id) {
      return(SafePointer<MenuItem>::create(
                text, Command(id, Function<void()>([line, text]() mutable {
            said(line, text + " -- chosen from the menu"_s);
         }))));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::SplitButtonDemo)
