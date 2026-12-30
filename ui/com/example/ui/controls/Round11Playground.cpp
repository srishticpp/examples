// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for round 11 -- what a disabled container does to the controls inside it.
//
// The form holds one of every common control. "Disable the form" switches the group box around them off: every
// control inside is drawn disabled and takes no press, click, wheel, key or text, while its own enabled flag stays
// as it was. "Disable Save on its own" switches one button off by its own flag, so enabling the form again shows
// that the button keeps its own state. A wheel over the disabled form still scrolls the page around it. Tab onto Find
// or Save to see their tooltips come for the keyboard; Escape takes one away.
//
// Every action a control reports is written to the log at the bottom, and Reset puts the form back.

#include "com/srishticpp/ui/Tooltip.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/control/Chip.hpp"
#include "com/srishticpp/ui/control/DefaultListModel.hpp"
#include "com/srishticpp/ui/control/Dial.hpp"
#include "com/srishticpp/ui/control/RangeSlider.hpp"
#include "com/srishticpp/ui/control/RatingControl.hpp"
#include "com/srishticpp/ui/control/SegmentedControl.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

class Round11Playground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Round 11 playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();

      shell->setSubtitle("Controls inside a disabled container"_s);
      log->setMaximumLines(500_si);
      SafePointer<SplitLayout> body = SafePointer<SplitLayout>::create(Orientation::VERTICAL, 8.0_sd);
      SafePointer<Component>   page = formPane(log);

      page->setLayoutParameters(page->layoutParameters().withSplitWeight(3.0_sd));
      log->setLayoutParameters(log->layoutParameters().withSplitWeight(1.0_sd));
      body->setResizable(true);
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(page);
      body->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(900.0_sd, 780.0_sd);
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

   /** Writes every ACTION and VALUE_CHANGED @p source dispatches itself to @p log, under @p name. */
   static void logEvents(SafePointer<Component> source, const String& name, SafePointer<LogView> log) {
      (void)source->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                        [name, log](SafePointer<Event> happened) mutable {
            if (happened->target().getPointer() == happened->currentTarget().getPointer()) {
               log->append(name + ": action"_s);
            }
         }));
      (void)source->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                        [name, log](SafePointer<Event> happened) mutable {
            const ValueEvent *value = Class::tryCast<ValueEvent>(happened.getPointer());

            if (value != null && happened->target().getPointer() == happened->currentTarget().getPointer()) {
               log->append(String::format("{}: \"{}\" -> \"{}\""_s, name, value->oldValue(), value->newValue()));
            }
         }));
   }

   static SafePointer<Component> formPane(SafePointer<LogView> log) {
      SafePointer<GroupBox>          group  = SafePointer<GroupBox>::create("Account"_s);
      SafePointer<FormLayout>        form   = SafePointer<FormLayout>::create();
      SafePointer<TextField>         name   = SafePointer<TextField>::create();
      SafePointer<SearchField>       search = SafePointer<SearchField>::create();
      SafePointer<ComboBox<String> > plan   = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<DefaultListModel<String> >::create(
                                            Array<String>::of("Free"_s, "Team"_s, "Enterprise"_s))));
      SafePointer<CheckBox>         notify  = SafePointer<CheckBox>::create("Send notifications"_s);
      SafePointer<RadioGroup>       cadence = SafePointer<RadioGroup>::create();
      SafePointer<RadioButton>      daily   = SafePointer<RadioButton>::create("Daily"_s);
      SafePointer<RadioButton>      weekly  = SafePointer<RadioButton>::create("Weekly"_s);
      SafePointer<Switch>           sync    = SafePointer<Switch>::create("Sync"_s);
      SafePointer<Slider>           volume  = SafePointer<Slider>::create(0.0_sd, 100.0_sd, 40.0_sd);
      SafePointer<RangeSlider>      hours   = SafePointer<RangeSlider>::create(0.0_sd, 24.0_sd, 9.0_sd, 17.0_sd);
      SafePointer<Dial>             balance = SafePointer<Dial>::create(-10.0_sd, 10.0_sd, 0.0_sd);
      SafePointer<RatingControl>    rating  = SafePointer<RatingControl>::create(5_si);
      SafePointer<SegmentedControl> view    = SafePointer<SegmentedControl>::create(
         Array<String>::of("Day"_s, "Week"_s, "Month"_s));
      SafePointer<Chip>        tag     = SafePointer<Chip>::create("Beta"_s);
      SafePointer<Hyperlink>   help    = SafePointer<Hyperlink>::create("Help with accounts"_s);
      SafePointer<ProgressBar> quota   = SafePointer<ProgressBar>::create(0.0_sd, 100.0_sd, 62.0_sd);
      SafePointer<Button>      cancel  = SafePointer<Button>::create("Cancel"_s);
      SafePointer<Button>      save    = SafePointer<Button>::create("Save"_s);
      SafePointer<Row>         radios  = SafePointer<Row>::create(12.0_sd);
      SafePointer<Row>         actions = SafePointer<Row>::create(10.0_sd);

      cadence->add(daily);
      cadence->add(weekly);
      radios->addChild(SafePointer<Component>(daily));
      radios->addChild(SafePointer<Component>(weekly));
      save->setPrimary(true);
      // Tab onto these: a tooltip shows for the keyboard as for the pointer, and Escape takes it away.
      save->setTooltip("Writes the account settings"_s);
      search->setRichTooltip(Tooltip::of("Searches every account by name or address."_s).withTitle("Find accounts"_s));
      actions->addChild(SafePointer<Component>(cancel));
      actions->addChild(SafePointer<Component>(save));
      form->addRow("Name"_s, SafePointer<Component>(name));
      form->addRow("Find"_s, SafePointer<Component>(search));
      form->addRow("Plan"_s, SafePointer<Component>(plan));
      form->addRow("Mail"_s, SafePointer<Component>(notify));
      form->addRow("Cadence"_s, SafePointer<Component>(radios));
      form->addRow("Devices"_s, SafePointer<Component>(sync));
      form->addRow("Volume"_s, SafePointer<Component>(volume));
      hours->setStep(0.5_sd);   // working hours by the half hour, not the slider's default hundredth
      form->addRow("Hours"_s, SafePointer<Component>(hours));
      form->addRow("Balance"_s, SafePointer<Component>(balance));
      form->addRow("Rating"_s, SafePointer<Component>(rating));
      form->addRow("View"_s, SafePointer<Component>(view));
      // At its own width, at the start: stretched across the form it read as a text field rather than a chip.
      tag->setLayoutParameters(tag->layoutParameters().withAlignment(LayoutParameters::Alignment::START,
                                                                     LayoutParameters::Alignment::CENTER));
      form->addRow("Tag"_s, SafePointer<Component>(tag));
      form->addRow("Help"_s, SafePointer<Component>(help));
      form->addRow("Quota"_s, SafePointer<Component>(quota));
      form->addRow(String::EMPTY, SafePointer<Component>(actions));
      group->content()->addChild(SafePointer<Component>(form));

      logEvents(name, "Name"_s, log);
      logEvents(search, "Find"_s, log);
      logEvents(plan, "Plan"_s, log);
      logEvents(notify, "Send notifications"_s, log);
      logEvents(daily, "Daily"_s, log);
      logEvents(weekly, "Weekly"_s, log);
      logEvents(sync, "Sync"_s, log);
      logEvents(volume, "Volume"_s, log);
      logEvents(hours, "Hours"_s, log);
      logEvents(balance, "Balance"_s, log);
      logEvents(rating, "Rating"_s, log);
      logEvents(view, "View"_s, log);
      logEvents(tag, "Tag"_s, log);
      logEvents(help, "Help"_s, log);
      logEvents(cancel, "Cancel"_s, log);
      logEvents(save, "Save"_s, log);

      SafePointer<CheckBox> formOff = box("Disable the form"_s, Function<void(sbool)>([group, log](sbool on) mutable {
            group->setEnabled(!on);
            log->append(on ? "Form disabled"_s : "Form enabled"_s);
         }));
      const String          saveOffText("Disable Save on its own"_s);
      SafePointer<CheckBox> saveOff = box(saveOffText, Function<void(sbool)>([save, log](sbool on) mutable {
            save->setEnabled(!on);
            log->append(on ? "Save disabled by its own flag"_s : "Save enabled by its own flag"_s);
         }));
      // Every control back to how the form opened, not only the two the first version reset.
      SafePointer<Button> reset = button("Reset"_s, Function<void()>([group, save, formOff, saveOff, name, search, plan,
                                                                      notify, cadence, sync, volume, hours, balance,
                                                                      rating, view, log]() mutable {
            group->setEnabled(true);
            save->setEnabled(true);
            formOff->setSelected(false);
            saveOff->setSelected(false);
            name->setText(String::EMPTY);
            search->setText(String::EMPTY);
            plan->clearSelection();
            notify->setSelected(false);
            cadence->clearSelection();
            sync->setSelected(false);
            volume->setValue(40.0_sd);
            hours->setValues(9.0_sd, 17.0_sd);
            balance->setValue(0.0_sd);
            rating->setValue(0.0_sd);
            view->setSelectedIndex(0_si);
            log->append("Reset"_s);
         }));
      // Wrapped, so a phone takes the boxes on two lines rather than cutting the last off at its edge.
      SafePointer<WrapLayout> boxes = SafePointer<WrapLayout>::create(16.0_sd, 8.0_sd);
      SafePointer<Column>     page  = SafePointer<Column>::create(12.0_sd);

      boxes->addChild(SafePointer<Component>(formOff));
      boxes->addChild(SafePointer<Component>(saveOff));
      boxes->addChild(SafePointer<Component>(reset));
      page->setLayoutParameters(page->layoutParameters().withMargin(Insets(4.0_sd)));
      page->addChild(SafePointer<Component>(boxes));
      page->addChild(SafePointer<Component>(group));
      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(page));

      // Down only: given a sideways scroll, the page grew wider than a phone and a tap on its edge slid it
      // sideways, cutting the names off at the left.
      scroller->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      return(SafePointer<Component>(scroller));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::Round11Playground)
