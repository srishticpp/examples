// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: read-only controls -- every control whose value the reader edits, bound one way to a source.
//
// Tick "Bind one way" and each control's value follows a source the program owns: the controls read as read-only
// -- no hover, no pressed state, no list or calendar that opens, the plain cursor -- but stay enabled, take the
// focus with Tab, and let the field's text be selected and copied. "Change the sources" moves every source, and the
// controls follow. "Disable all" and "Field asks read-only" are the application's own requests, kept apart from
// the binding: untick "Bind one way" and each control is back to exactly what the application asked. The button
// "Caption bound" has only its caption bound, and still acts. The log on the right says what happened.
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/PropertyBinding.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/TimeZone.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using com::srishticpp::time::Date;
using com::srishticpp::time::TimeZone;

namespace com::example::ui::controls {

/** @brief Every control whose value the reader edits, bound one way on request, with an event log. */
class ReadOnlyPlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Row>    page     = SafePointer<Row>::create(24.0_sd);
      SafePointer<Column> controls = SafePointer<Column>::create(8.0_sd);
      SafePointer<Column> side     = SafePointer<Column>::create(8.0_sd);
      SafePointer<Column> log      = SafePointer<Column>::create(2.0_sd);

      // The sources the program owns, and the controls that follow them while "Bind one way" is ticked.
      Property<String>  text("Set by the program"_s);
      Property<sbool>   flag(true);
      Property<sdouble> level(40.0_sd);
      Property<sdouble> stars(3.0_sd);
      Property<Date>    when(Date::of(2026_si, 12_si, 2_si, 9_si, TimeZone::utc()));
      Property<sint>    choice(1_si);
      Property<String>  caption("Caption bound"_s);

      SafePointer<TextField>        field    = SafePointer<TextField>::create("Ada"_s);
      SafePointer<CheckBox>         check    = SafePointer<CheckBox>::create("Check box"_s);
      SafePointer<Switch>           toggle   = SafePointer<Switch>::create("Switch"_s);
      SafePointer<RadioButton>      radio    = SafePointer<RadioButton>::create("Radio button"_s);
      SafePointer<ToggleButton>     button   = SafePointer<ToggleButton>::create("Toggle button"_s);
      SafePointer<Slider>           slider   = SafePointer<Slider>::create(0.0_sd, 100.0_sd, 10.0_sd);
      SafePointer<Dial>             dial     = SafePointer<Dial>::create(0.0_sd, 100.0_sd, 10.0_sd);
      SafePointer<RatingControl>    rating   = SafePointer<RatingControl>::create(5_si);
      SafePointer<DateTimePicker>   picker   = SafePointer<DateTimePicker>::create();
      SafePointer<SegmentedControl> segments = SafePointer<SegmentedControl>::create(
         Array<String>::of("Day"_s, "Week"_s, "Month"_s));
      SafePointer<TabView>         tabs    = SafePointer<TabView>::create();
      SafePointer<StringListModel> colours = SafePointer<StringListModel>::create(
         Array<String>::of("Red"_s, "Green"_s, "Blue"_s));
      SafePointer<ComboBox<String> > combo =
         SafePointer<ComboBox<String> >::create(SafePointer<ListModel<String> >(colours));
      SafePointer<Button> act = SafePointer<Button>::create("Act"_s);

      (void)tabs->addTab(Tab("one"_s, "One"_s, SafePointer<Component>(SafePointer<Label>::create("First page"_s))));
      (void)tabs->addTab(Tab("two"_s, "Two"_s, SafePointer<Component>(SafePointer<Label>::create("Second page"_s))));
      Array<SafePointer<Component> > all = Array<SafePointer<Component> >::of(
         SafePointer<Component>(field), SafePointer<Component>(check), SafePointer<Component>(toggle),
         SafePointer<Component>(radio), SafePointer<Component>(button), SafePointer<Component>(slider),
         SafePointer<Component>(dial), SafePointer<Component>(rating), SafePointer<Component>(picker),
         SafePointer<Component>(segments), SafePointer<Component>(tabs), SafePointer<Component>(combo));

      for (const SafePointer<Component>& control : all) {
         controls->addChild(control);
      }
      controls->addChild(SafePointer<Component>(act));
      act->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([log](SafePointer<Event>) mutable {
            note(log, "The button acted: its bound caption restricts nothing"_s);
         }));

      SafePointer<CheckBox> bindAll   = SafePointer<CheckBox>::create("Bind one way"_s);
      SafePointer<CheckBox> disable   = SafePointer<CheckBox>::create("Disable all"_s);
      SafePointer<CheckBox> askLocked = SafePointer<CheckBox>::create("Field asks read-only"_s);
      SafePointer<Button>   change    = SafePointer<Button>::create("Change the sources"_s);
      SafePointer<Button>   reset     = SafePointer<Button>::create("Reset"_s);
      // Shared by the handlers below: the bindings live as long as the window does.
      SafePointer<DynamicArray<PropertyBinding> > held = SafePointer<DynamicArray<PropertyBinding> >::create();

      (void)act->textProperty().bind(caption);
      bindAll->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                   [ = ](SafePointer<Event>) mutable {
            if (bindAll->isSelected()) {
               held->add(field->textProperty().bind(text));
               held->add(check->selectedProperty().bind(flag));
               held->add(toggle->selectedProperty().bind(flag));
               held->add(radio->selectedProperty().bind(flag));
               held->add(button->selectedProperty().bind(flag));
               held->add(slider->valueProperty().bind(level));
               held->add(dial->valueProperty().bind(level));
               held->add(rating->valueProperty().bind(stars));
               held->add(picker->valueProperty().bind(when));
               held->add(segments->selectedIndexProperty().bind(choice));
               held->add(tabs->selectedIndexProperty().bind(choice));
               held->add(combo->selectedIndexProperty().bind(choice));
               note(log, String::format("Bound one way: {} read-only, field read-only={}"_s, countReadOnly(all),
                                        field->isReadOnly()));
            } else {
               for (PropertyBinding& binding : held.get()) {
                  binding.unbind();
               }
               held->clear();
               note(log, String::format("Unbound: {} read-only, slider enabled={}, field read-only={}"_s,
                                        countReadOnly(all), slider->isEnabled(), field->isReadOnly()));
            }
         }));
      disable->addEventListener(EventType::ACTION,
                                Function<void(SafePointer<Event>)>([ = ](SafePointer<Event>) mutable {
            for (SafePointer<Component> control : all) {   // not const: each is changed
               control->setEnabled(!disable->isSelected());
            }
            note(log, disable->isSelected() ? "Disabled: the application's request"_s : "Enabled again"_s);
         }));
      askLocked->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                     [ = ](SafePointer<Event>) mutable {
            field->setEditable(!askLocked->isSelected());
            note(log, String::format("Field editable asked={}, read-only now={}"_s, !askLocked->isSelected(),
                                     field->isReadOnly()));
         }));
      change->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([ = ](SafePointer<Event>) mutable {
            Property<String>  t = text;
            Property<sbool>   f = flag;
            Property<sdouble> l = level;
            Property<sdouble> s = stars;
            Property<sint>    c = choice;
            Property<String>  n = caption;

            t.set(t.get().equals("Set by the program"_s) ? "Changed by the program"_s : "Set by the program"_s);
            f.set(!f.get());
            l.set(l.get() >= 80.0_sd ? 20.0_sd : l.get() + 20.0_sd);
            s.set(s.get() >= 5.0_sd ? 1.0_sd : s.get() + 1.0_sd);
            c.set((c.get() + 1_si) % 2_si);
            n.set(n.get().equals("Caption bound"_s) ? "Caption changed"_s : "Caption bound"_s);
            note(log, "The sources changed"_s);
         }));
      reset->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([ = ](SafePointer<Event>) mutable {
            for (PropertyBinding& binding : held.get()) {
               binding.unbind();
            }
            held->clear();
            bindAll->setSelected(false);
            disable->setSelected(false);
            askLocked->setSelected(false);
            for (SafePointer<Component> control : all) {   // not const: each is changed
               control->setEnabled(true);
            }
            field->setEditable(true);
            for (const SafePointer<Component>& line : log->children()) {   // only read: removeChild takes a copy
               (void)log->removeChild(line);
            }
            note(log, "Reset"_s);
         }));

      side->addChild(SafePointer<Component>(SafePointer<Label>::create("Controls"_s)));
      side->addChild(SafePointer<Component>(bindAll));
      side->addChild(SafePointer<Component>(disable));
      side->addChild(SafePointer<Component>(askLocked));
      side->addChild(SafePointer<Component>(change));
      side->addChild(SafePointer<Component>(reset));
      side->addChild(SafePointer<Component>(SafePointer<Label>::create("Event log"_s)));
      side->addChild(SafePointer<Component>(log));
      controls->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)).withGrow(1.0_sd));
      side->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)).withGrow(1.0_sd));
      page->addChild(SafePointer<Component>(controls));
      page->addChild(SafePointer<Component>(side));
      SafePointer<Column> root = SafePointer<Column>::create();

      root->addChild(SafePointer<Component>(page));
      note(log, "Ready: tick Bind one way"_s);
      Window::builder().title("Read-only controls"_s).bounds(Rectangle(100.0_sd, 80.0_sd, 900.0_sd, 760.0_sd))
      .content(root).build().show();
   }

private:
   /// The log keeps its newest lines.
   static constexpr sint LOG_LINES = 14_si;

   /** @brief Adds a line to the log, dropping the oldest past LOG_LINES. */
   static void note(SafePointer<Column> log, const String& line) {
      if (log->childCount() >= LOG_LINES) {
         (void)log->removeChild(log->children()[0_si]);
      }
      log->addChild(SafePointer<Component>(SafePointer<Label>::create(line)));
   }

   /** @brief How many of @p controls read as read-only now. */
   static sint countReadOnly(const Array<SafePointer<Component> >& controls) {
      sint count = 0_si;

      for (const SafePointer<Component>& control : controls) {
         count += control->isReadOnly() ? 1_si : 0_si;
      }
      return(count);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::ReadOnlyPlayground)
