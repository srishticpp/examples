// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the standard controls, and how each one reports what changed.
//
// Every control here is wired to the same line at the foot of the window, so
// what a gesture reports is visible as it happens: a button reports an ACTION,
// a toggle reports the state it is now in, a field reports its text as it is
// typed, and a list or a combo box reports what is selected.
//
// The controls are the ones an application reaches for first -- buttons and
// toggles, the text inputs, the choices, and the two that report progress --
// each in its own group, so what belongs together is together.
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/ControlsParts.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief The standard controls, and how each one reports what changed. */
class ControlsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Controls"_s);

      shell->setSubtitle("Every standard control, and what each one reports"_s);

      ControlsParts parts;

      parts.setSaid(SafePointer<Label>::create("Nothing has happened yet"_s));
      parts.setProgress(SafePointer<ProgressBar>::create(0.0_sd, 100.0_sd, 40.0_sd));
      parts.setSpinner(SafePointer<Spinner>::create());

      SafePointer<Column> body = SafePointer<Column>::create(14.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(heading("Pressing and toggling"_s)));
      body->addChild(pressing(parts));
      body->addChild(SafePointer<Component>(heading("One of several"_s)));
      body->addChild(choosing(parts));
      body->addChild(SafePointer<Component>(heading("Typing"_s)));
      body->addChild(typing(parts));
      body->addChild(SafePointer<Component>(heading("Choosing from a list"_s)));
      body->addChild(listing(parts));
      body->addChild(SafePointer<Component>(heading("Reporting progress"_s)));
      body->addChild(progressing(parts));

      // A scroll view shows its content at the size the content asked for
      // and does not read the margin around it, so the margin goes on a
      // column inside the scroller rather than on the scroller's content.
      SafePointer<Column> scrolled = SafePointer<Column>::create(0.0_sd);

      scrolled->addChild(SafePointer<Component>(body));

      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(
         SafePointer<Component>(scrolled));

      scroller->setLayoutParameters(scroller->layoutParameters().withGrow(1.0_sd));

      // The line that says what just happened stays out of the scroller: a
      // report that scrolls off the screen reports to nobody.
      SafePointer<Column> root = SafePointer<Column>::create(8.0_sd);

      parts.getSaid()->setLayoutParameters(
         parts.getSaid()->layoutParameters().withMargin(Insets(0.0_sd, 16.0_sd, 8.0_sd,
                                                               16.0_sd)));
      root->addChild(SafePointer<Component>(scroller));
      root->addChild(SafePointer<Component>(parts.getSaid()));
      shell->setContent(SafePointer<Component>(root));
      shell->setStatusText("The line above the foot says what the last gesture "
                           "reported"_s);
      shell->setCentredBounds(900.0_sd, 700.0_sd);
      shell->open();
   }

private:
   /** @brief A button, a primary button, a toggle, a check box, and a switch. */
   static SafePointer<Component> pressing(ControlsParts parts) {
      SafePointer<Row>    row     = SafePointer<Row>::create(10.0_sd);
      SafePointer<Button> apply   = SafePointer<Button>::create("Apply"_s);
      SafePointer<Button> primary = SafePointer<Button>::create("Save"_s);

      primary->setPrimary(true);
      onAction(parts, SafePointer<Component>(apply), Function<String()>([]() {
            return("Apply -- a button reports an ACTION and nothing else"_s);
         }));
      onAction(parts, SafePointer<Component>(primary), Function<String()>([]() {
            return("Save -- the primary button carries the accent, not a "
                   "different event"_s);
         }));
      row->addChild(SafePointer<Component>(apply));
      row->addChild(SafePointer<Component>(primary));

      SafePointer<ToggleButton> toggle = SafePointer<ToggleButton>::create("Wrap lines"_s);

      onAction(parts, SafePointer<Component>(toggle), Function<String()>([toggle]() mutable {
            return("Wrap lines is "_s + yesNo(toggle->isSelected()));
         }));
      row->addChild(SafePointer<Component>(toggle));

      SafePointer<CheckBox> check = SafePointer<CheckBox>::create("Enable "
                                                                  "notifications"_s);

      onAction(parts, SafePointer<Component>(check), Function<String()>([check]() mutable {
            return("Notifications are "_s + yesNo(check->isSelected()));
         }));
      row->addChild(SafePointer<Component>(check));

      SafePointer<Switch> live = SafePointer<Switch>::create("Auto discover"_s);

      onAction(parts, SafePointer<Component>(live), Function<String()>([live]() mutable {
            return("Auto discover is "_s + yesNo(live->isSelected()));
         }));
      row->addChild(SafePointer<Component>(live));

      SafePointer<Button> refused = SafePointer<Button>::create("Not available"_s);

      // Disabled, and therefore silent: a control that reports while it is
      // refusing is worse than one that says nothing.
      refused->setEnabled(false);
      row->addChild(SafePointer<Component>(refused));
      return(SafePointer<Component>(row));
   }

   /** @brief A radio group: one of several, and only one. */
   static SafePointer<Component> choosing(ControlsParts parts) {
      SafePointer<Row>        row   = SafePointer<Row>::create(10.0_sd);
      SafePointer<RadioGroup> group = SafePointer<RadioGroup>::create();

      const Array<String> names = Array<String>::of("Development"_s, "Evaluation"_s, "Distribution"_s);

      for (sint i = 0_si; i < 3_si; ++i) {
         SafePointer<RadioButton> button = SafePointer<RadioButton>::create(names[i]);

         group->add(button);
         // The first one is on to begin with: a group of radio buttons with
         // none chosen is a question nobody has answered, which is not what a
         // licence type is.
         button->setSelected(i == 0_si);
         onAction(parts, SafePointer<Component>(button), Function<String()>([button]() mutable {
               return("Licence type: "_s + button->text());
            }));
         row->addChild(SafePointer<Component>(button));
      }
      return(SafePointer<Component>(row));
   }

   /** @brief The text inputs, each reporting as it is typed into. */
   static SafePointer<Component> typing(ControlsParts parts) {
      SafePointer<FormLayout> form = SafePointer<FormLayout>::create();

      form->setNameWidth(120.0_sd);
      form->setFieldWidth(360.0_sd);

      SafePointer<TextField> plain = SafePointer<TextField>::create("Example "
                                                                    "Corporation"_s);

      onValue(parts, SafePointer<Component>(plain), Function<String()>([plain]() mutable {
            return("Organization is now \""_s + plain->text() + "\""_s);
         }));
      form->addRow("Organization"_s, SafePointer<Component>(plain), String::EMPTY, true);

      SafePointer<PasswordField> secret = SafePointer<PasswordField>::create();

      secret->setText("hunter2"_s);
      onValue(parts, SafePointer<Component>(secret), Function<String()>([secret]() mutable {
            // The text is never reported: a password field that said what was in
            // it would be a password field for exactly as long as nobody looked.
            return(String::format("Passphrase is {} characters"_s, secret->text().length()));
         }));
      form->addRow("Passphrase"_s, SafePointer<Component>(secret));

      SafePointer<SearchField> search = SafePointer<SearchField>::create();

      search->setPlaceholder("Search modules..."_s);
      onAction(parts, SafePointer<Component>(search), Function<String()>([search]() mutable {
            return("Search run for \""_s + search->text() + "\""_s);
         }));
      form->addRow("Search"_s, SafePointer<Component>(search),
                   "Enter or the magnifier runs it; the cross empties it"_s);

      SafePointer<NumericField> machines = SafePointer<NumericField>::create(5.0_sd);

      machines->setRange(1.0_sd, 500.0_sd);
      onValue(parts, SafePointer<Component>(machines), Function<String()>([machines]() mutable {
            return("Machines: "_s + machines->text());
         }));
      form->addRow("Machines"_s, SafePointer<Component>(machines),
                   "Arrows step, Page keys step by ten"_s);

      SafePointer<TextArea> notes = SafePointer<TextArea>::create(
         "Several lines of text,\nwhich a text area holds\nand a field does not."_s);

      onValue(parts, SafePointer<Component>(notes), Function<String()>([notes]() mutable {
            return(String::format("Notes hold {} characters"_s, notes->text().length()));
         }));
      form->addRow("Notes"_s, SafePointer<Component>(notes));
      return(SafePointer<Component>(form));
   }

   /** @brief A combo box and a list: the same choice, two shapes. */
   static SafePointer<Component> listing(ControlsParts parts) {
      SafePointer<Row>    row     = SafePointer<Row>::create(16.0_sd);
      const Array<String> modules = Array<String>::of(
         "httpserver"_s, "unicode"_s, "math"_s, "ui"_s,
         "json"_s, "audio"_s, "video"_s, "cache"_s);
      SafePointer<ComboBox<String> > combo = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(modules)));

      combo->selectIndex(0_si);
      onValue(parts, SafePointer<Component>(combo), Function<String()>([combo]() mutable {
            return("Combo box chose "_s +
                   (combo->selectedItem().isPresent() ? combo->selectedItem().get() :
                    "nothing"_s));
         }));
      row->addChild(SafePointer<Component>(combo));

      SafePointer<ListView<String> > list = SafePointer<ListView<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(modules)));

      list->setLayoutParameters(list->layoutParameters().withGrow(1.0_sd));
      (void)list->addEventListener(EventType::SELECTION_CHANGED,
                                   Function<void(SafePointer<Event>)>([parts, list](SafePointer<Event>) mutable {
            said(parts, "List selected "_s +
                 (list->selectedItem().isPresent() ? list->selectedItem().get() :
                  "nothing"_s));
         }));
      row->addChild(SafePointer<Component>(list));
      return(SafePointer<Component>(row));
   }

   /** @brief The two controls that say work is happening. */
   static SafePointer<Component> progressing(ControlsParts parts) {
      SafePointer<Row>    row  = SafePointer<Row>::create(10.0_sd);
      SafePointer<Button> less = SafePointer<Button>::create("Less"_s);
      SafePointer<Button> more = SafePointer<Button>::create("More"_s);

      parts.getProgress()->setLayoutParameters(
         parts.getProgress()->layoutParameters().withGrow(1.0_sd));
      onAction(parts, SafePointer<Component>(less), Function<String()>([parts]() mutable {
            parts.getProgress()->setValue(Math::max(0.0_sd, parts.getProgress()->value() - 10.0_sd));
            return(String::format("Progress at {} of 100"_s, static_cast<sint>(parts.getProgress()->value())));
         }));
      onAction(parts, SafePointer<Component>(more), Function<String()>([parts]() mutable {
            parts.getProgress()->setValue(Math::min(100.0_sd, parts.getProgress()->value() + 10.0_sd));
            return(String::format("Progress at {} of 100"_s, static_cast<sint>(parts.getProgress()->value())));
         }));

      SafePointer<Slider> slider = SafePointer<Slider>::create(0.0_sd, 100.0_sd, 45.0_sd);

      slider->setLayoutParameters(slider->layoutParameters().withGrow(1.0_sd));
      onValue(parts, SafePointer<Component>(slider), Function<String()>([slider]() mutable {
            return("Slider at "_s + String::valueOf(static_cast<sint>(slider->value())));
         }));
      row->addChild(SafePointer<Component>(slider));
      row->addChild(SafePointer<Component>(parts.getProgress()));
      row->addChild(SafePointer<Component>(less));
      row->addChild(SafePointer<Component>(more));
      // A spinner is what a progress bar cannot be: work that is running with
      // no idea how far along it is.
      row->addChild(SafePointer<Component>(parts.getSpinner()));
      return(SafePointer<Component>(row));
   }

   static void said(ControlsParts parts, const String& what) {
      parts.getSaid()->setText(what);
   }

   static SafePointer<Label> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   /** @brief Reports @p what whenever @p control fires an ACTION. */
   static void onAction(ControlsParts parts, SafePointer<Component> control,
                        Function<String()> what) {
      (void)control->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>([parts, what](SafePointer<Event>) mutable {
            said(parts, what.apply());
         }));
   }

   /** @brief Reports @p what whenever @p control's value changes. */
   static void onValue(ControlsParts parts, SafePointer<Component> control,
                       Function<String()> what) {
      (void)control->addEventListener(EventType::VALUE_CHANGED,
                                      Function<void(SafePointer<Event>)>([parts, what](SafePointer<Event>) mutable {
            said(parts, what.apply());
         }));
   }

   static String yesNo(sbool value) {
      return(String(value ? "on" : "off"));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::ControlsDemo)
