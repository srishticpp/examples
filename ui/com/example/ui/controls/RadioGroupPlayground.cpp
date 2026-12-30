// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a radio group's selected index -- the selection as a number, and who owns the group.
//
// Four sizes in one group, one of them disabled. The index the group holds shows above them and in the log. "Index
// both ways" ties the group to a number the program keeps, so a press moves the number and "Source: next" moves the
// press; "Index one way" makes the number the group's owner, so a press is passed over and "Select from code" is
// refused, as the log says; "Source: no member" asks for an index no button has, which shows none and is reported.
// "Buttons one way" binds each button's own selection instead -- the other way to own a group -- and is refused
// while the index is bound one way, as the index is while the buttons are. "Add a button" and "Remove the first"
// change who is in the group under any of them. "Right to left", "Next theme" and "Reset" do what they say.
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/PropertyBinding.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/UiExceptionHandler.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using com::srishticpp::ui::theme::Theme;
using com::srishticpp::ui::theme::ThemeManager;

namespace com::example::ui::controls {

/** @brief One radio group, its index bound either way or its buttons bound, with an event log and a reset. */
class RadioGroupPlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Row>    page    = SafePointer<Row>::create(24.0_sd);
      SafePointer<Column> choices = SafePointer<Column>::create(8.0_sd);
      SafePointer<Column> side    = SafePointer<Column>::create(8.0_sd);
      SafePointer<Column> log     = SafePointer<Column>::create(2.0_sd);
      SafePointer<Label>  shown   = SafePointer<Label>::create(String::EMPTY);
      SafePointer<State>  state   = SafePointer<State>::create();

      state->dLog     = log;
      state->dShown   = shown;
      state->dChoices = choices;
      choices->addChild(SafePointer<Component>(SafePointer<Label>::create("Size"_s)));
      choices->addChild(SafePointer<Component>(shown));
      for (const String& name : Array<String>::of("Small"_s, "Medium"_s, "Large"_s, "Huge (disabled)"_s)) {
         addButton(state, name);
      }
      state->dButtons[3_si]->setEnabled(false);
      // Held weakly: the state holds the group and the source these observers are kept by.
      const WeakPointer<State> weak(state);

      (void)state->dGroup.selectedIndexProperty().observe(Function<void(sint)>([weak](sint now) {
            SafePointer<State> live = weak.lock();

            if (live) {
               showIndex(live);
               note(live, String::format("Index told: {}"_s, now));
            }
         }));
      (void)state->dSource.observe(Function<void(sint)>([weak](sint) {
            SafePointer<State> live = weak.lock();

            if (live) {
               showIndex(live);
            }
         }));
      Application::setExceptionHandler(UiExceptionHandler(Function<void(Throwable)>([weak](Throwable failure) {
            SafePointer<State> live = weak.lock();

            if (live) {
               note(live, "Reported: "_s + failure.getMessage());
            }
         })));

      SafePointer<CheckBox> both    = SafePointer<CheckBox>::create("Index both ways"_s);
      SafePointer<CheckBox> oneWay  = SafePointer<CheckBox>::create("Index one way"_s);
      SafePointer<CheckBox> buttons = SafePointer<CheckBox>::create("Buttons one way"_s);
      SafePointer<Row>      source  = SafePointer<Row>::create(8.0_sd);
      SafePointer<Row>      members = SafePointer<Row>::create(8.0_sd);
      SafePointer<Row>      look    = SafePointer<Row>::create(8.0_sd);

      both->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([ = ](SafePointer<Event>) mutable {
            if (both->isSelected()) {
               // A source bound one way cannot also be kept in step both ways: refused, and said in the log.
               attempt(state, "Bind the index both ways"_s, Function<void()>([state]() mutable {
                  state->dBoth = state->dGroup.selectedIndexProperty().bindBidirectional(state->dSource);
                  note(state, String::format("Bound both ways to the source, {}"_s, state->dSource.get()));
               }));
               both->setSelected(!state->dBoth.isNull() && state->dBoth.isActive());
            } else {
               letGo(state->dBoth);
               note(state, "Both-ways binding let go"_s);
            }
         }));
      oneWay->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([ = ](SafePointer<Event>) mutable {
            if (oneWay->isSelected()) {
               attempt(state, "Bind the index one way"_s, Function<void()>([state]() mutable {
                  state->dOneWay = state->dGroup.selectedIndexProperty().bind(state->dSource);
               }));
               oneWay->setSelected(state->dGroup.selectedIndexProperty().isBound());
            } else {
               letGo(state->dOneWay);
               note(state, "One-way index let go: the group is the reader's again"_s);
            }
         }));
      buttons->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([ = ](SafePointer<Event>) mutable {
            if (buttons->isSelected()) {
               attempt(state, "Bind each button one way"_s, Function<void()>([state]() mutable {
                  for (sint i = 0_si; i < state->dButtons.size(); ++i) {
                     const sint at = i;

                     state->dButtonLinks.add(state->dButtons[i]->selectedProperty().bind(
                                                state->dSource, Function<sbool(sint)>([at](sint wanted) {
                        return(wanted == at);
                     })));
                  }
               }));
               if (state->dButtonLinks.size() < state->dButtons.size()) {
                  unbindButtons(state);
                  buttons->setSelected(false);
               }
            } else {
               unbindButtons(state);
               note(state, "Button bindings let go"_s);
            }
         }));
      source->addChild(button("Source: next"_s, Function<void()>([state]() mutable {
            Property<sint> wanted = state->dSource;       // set() is not const

            attempt(state, "Source: next"_s, Function<void()>([state, wanted]() mutable {
               wanted.set(wanted.get() >= 2_si ? -1_si : wanted.get() + 1_si);
            }));
         })));
      source->addChild(button("Source: no member"_s, Function<void()>([state]() mutable {
            Property<sint> wanted = state->dSource;

            attempt(state, "Source: no member"_s, Function<void()>([wanted]() mutable {
               wanted.set(9_si);
            }));
         })));
      source->addChild(button("Select from code"_s, Function<void()>([state]() mutable {
            attempt(state, "setSelectedIndex(0)"_s, Function<void()>([state]() mutable {
               state->dGroup.setSelectedIndex(0_si);
            }));
         })));
      source->addChild(button("Clear"_s, Function<void()>([state]() mutable {
            attempt(state, "clearSelection()"_s, Function<void()>([state]() mutable {
               state->dGroup.clearSelection();
            }));
         })));
      members->addChild(button("Add a button"_s, Function<void()>([state]() mutable {
            attempt(state, "Add a button"_s, Function<void()>([state]() mutable {
               addButton(state, String::format("Extra {}"_s, state->dButtons.size() - 3_si));
            }));
         })));
      members->addChild(button("Remove the first"_s, Function<void()>([state]() mutable {
            if (state->dButtons.size() == 0_si) {
               return;
            }
            SafePointer<RadioButton> first = state->dButtons[0_si];

            (void)state->dGroup.remove(first);
            (void)state->dChoices->removeChild(SafePointer<Component>(first));
            state->dButtons.removeAt(0_si);
            note(state, "Removed "_s + first->text());
            showIndex(state);
         })));
      look->addChild(button("Right to left"_s, Function<void()>([page]() mutable {
            SafePointer<Row> mirrored = page;

            mirrored->setLayoutDirection(mirrored->layoutDirection() == LayoutDirection::RIGHT_TO_LEFT ?
                                         LayoutDirection::INHERIT : LayoutDirection::RIGHT_TO_LEFT);
         })));
      look->addChild(button("Next theme"_s, Function<void()>([state]() mutable {
            const Array<Theme> themes = Array<Theme>::of(Theme::light(), Theme::dark(), Theme::highContrast());

            ThemeManager::setTheme(themes[state->dTheme % themes.length()]);
            ++state->dTheme;
         })));
      look->addChild(button("Reset"_s, Function<void()>([ = ]() mutable {
            letGo(state->dBoth);
            letGo(state->dOneWay);
            unbindButtons(state);
            both->setSelected(false);
            oneWay->setSelected(false);
            buttons->setSelected(false);
            state->dSource.set(1_si);
            state->dGroup.clearSelection();
            ThemeManager::clearOverride();
            page->setLayoutDirection(LayoutDirection::INHERIT);
            for (const SafePointer<Component>& line : log->children()) {   // only read: removeChild takes a copy
               (void)log->removeChild(line);
            }
            note(state, "Reset"_s);
         })));

      side->addChild(SafePointer<Component>(SafePointer<Label>::create("Owners"_s)));
      side->addChild(SafePointer<Component>(both));
      side->addChild(SafePointer<Component>(oneWay));
      side->addChild(SafePointer<Component>(buttons));
      side->addChild(SafePointer<Component>(source));
      side->addChild(SafePointer<Component>(members));
      side->addChild(SafePointer<Component>(look));
      side->addChild(SafePointer<Component>(SafePointer<Label>::create("Event log"_s)));
      side->addChild(SafePointer<Component>(log));
      choices->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
      side->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)).withGrow(1.0_sd));
      page->addChild(SafePointer<Component>(choices));
      page->addChild(SafePointer<Component>(side));
      showIndex(state);
      note(state, "Ready: press a size, or bind the index"_s);
      Window::builder().title("Radio group index"_s).bounds(Rectangle(100.0_sd, 80.0_sd, 960.0_sd, 640.0_sd))
      .content(page).build().show();
   }

private:
   /** @brief What the handlers share; lives as long as the window's handlers do. */
   struct State {
      RadioGroup                              dGroup;
      DynamicArray<SafePointer<RadioButton> > dButtons;
      Property<sint>                          dSource{ 1_si };
      PropertyBinding                         dBoth{ null };
      PropertyBinding                         dOneWay{ null };
      DynamicArray<PropertyBinding>           dButtonLinks;
      SafePointer<Column>                     dLog;
      SafePointer<Column>                     dChoices;
      SafePointer<Label>                      dShown;
      sint                                    dTheme = 0_si;
   };

   /// The log keeps its newest lines.
   static constexpr sint LOG_LINES = 16_si;

   /** @brief A button running @p action. */
   static SafePointer<Component> button(const String& caption, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(caption);

      made->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
      return(SafePointer<Component>(made));
   }

   /** @brief Adds a size button to the group and the page, logging its events. */
   static void addButton(SafePointer<State> state, const String& name) {
      SafePointer<RadioButton>       made = SafePointer<RadioButton>::create(name);
      const WeakPointer<RadioButton> weak(made);
      const WeakPointer<State>       shared(state);

      made->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>([weak, shared](SafePointer<Event>) {
            SafePointer<RadioButton> live  = weak.lock();
            SafePointer<State>       owner = shared.lock();

            if (live && owner) {
               note(owner, live->text() + (live->isSelected() ? " selected"_s : " deselected"_s));
            }
         }));
      state->dGroup.add(made);
      state->dButtons.add(made);
      state->dChoices->addChild(SafePointer<Component>(made));
      showIndex(state);
   }

   /** @brief Lets @p binding go, if one was made: a binding never made is the null one. */
   static void letGo(PropertyBinding& binding) {
      if (!binding.isNull()) {
         binding.unbind();
      }
   }

   /** @brief Lets every button's own binding go. */
   static void unbindButtons(SafePointer<State> state) {
      for (PropertyBinding& link : state->dButtonLinks) {
         link.unbind();
      }
      state->dButtonLinks.clear();
   }

   /** @brief Runs @p action, logging a refusal rather than letting it escape the handler. */
   static void attempt(SafePointer<State> state, const String& what, Function<void()> action) {
      try {
         action.apply();
      } catch (const Throwable& refused) {     // IllegalStateException, IndexOutOfBoundsException and their kin
         note(state, what + " refused: "_s + refused.getMessage());
      }
   }

   /** @brief Writes the group's index and the source's above the sizes. */
   static void showIndex(SafePointer<State> state) {
      state->dShown->setText(String::format("Index {}, source {}"_s, state->dGroup.selectedIndex(),
                                            state->dSource.get()));
   }

   /** @brief Adds a line to the log, dropping the oldest past LOG_LINES. */
   static void note(SafePointer<State> state, const String& line) {
      SafePointer<Column> log = state->dLog;

      if (log->childCount() >= LOG_LINES) {
         (void)log->removeChild(log->children()[0_si]);
      }
      SafePointer<Label> entry = SafePointer<Label>::create(line);

      entry->setSecondary(true);
      log->addChild(SafePointer<Component>(entry));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::RadioGroupPlayground)
