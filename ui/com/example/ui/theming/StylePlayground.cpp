// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: style sheets on components, every pilot control in every state.
//
// The playground for the component style engine. Each pilot control -- Button, ToggleButton, CheckBox, TextField,
// Label, Card -- stands in each state it can be in: resting, primary, checked, mixed, read-only, disabled. A sheet
// typed in the editor is parsed and installed application-wide, and its diagnostics are listed; presets show the
// scopes, token redefinition, variables, em units, opacity, logical paddings in either direction, and what high
// contrast does to a sheet. "No sheet" and "Reset" return everything to the theme, which is what an application that
// never installs a sheet looks like.
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/style/StyleSheetException.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::style;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::theming {

/** @brief What the playground's controls share: the window, the editor, the log and the installed sheets. */
struct StylePlaygroundState {
   SafePointer<SrishtiWindow> dShell;
   SafePointer<TextArea>      dEditor;
   SafePointer<Column>        dLog;
   SafePointer<Column>        dScoped;
   StyleSheet                 dApplied{ null };
   StyleSheet                 dSubtree{ null };
   /// The first #saveButton: its computed style's diagnostics are the compute-time channel the log shows.
   SafePointer<Button>        dProbe{ null };
   sint                       dLogged = 0_si;
};

/** @brief Puts each pilot control into each state and restyles them from a sheet typed at run time. */
class StylePlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<StylePlaygroundState> state = SafePointer<StylePlaygroundState>::create();

      state->dShell = SafePointer<SrishtiWindow>::create("Style sheets"_s);
      state->dShell->setSubtitle("CSS on components: cascade, states, variables, tokens"_s);
      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(heading("Presets"_s));
      body->addChild(presets(state));
      body->addChild(heading("Every pilot control in every state (application and window scope)"_s));
      body->addChild(controls(state));
      body->addChild(heading("A subtree with a sheet of its own (subtree scope)"_s));
      state->dScoped = SafePointer<Column>::create(8.0_sd);
      state->dScoped->addStyleClass("scoped"_s);
      state->dScoped->addChild(controls(state));
      body->addChild(state->dScoped);
      body->addChild(heading("Sheet"_s));
      state->dEditor = SafePointer<TextArea>::create();
      state->dEditor->setText("Button.primary { background-color: #7c3aed; border-radius: 14px }\n"
                              "Button:hover { background-color: var(--accent-hover) }\n"
                              "CheckBox { accent-color: #16a34a }\n"
                              "TextField:read-only { background-color: #fef3c7 }\n"
                              "Label.heading { font-size: 1.25em; color: var(--accent) }\n"_s);
      // CSS is not prose: the editor checks no spelling.
      state->dEditor->setSpellCheckEnabled(false);
      body->addChild(state->dEditor);
      body->addChild(applyRow(state));
      body->addChild(heading("Log"_s));
      state->dLog = SafePointer<Column>::create(2.0_sd);
      body->addChild(state->dLog);
      // A scroll view ignores its content's margin, so the margin sits on a column inside it; and it scrolls
      // vertically only, so the preset row wraps to the window's width.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(body);
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(page);

      scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);

      state->dShell->setContent(scroll);
      state->dShell->setStatusText("No sheet installed: every control paints with its theme tokens"_s);
      state->dShell->setCentredBounds(980.0_sd, 820.0_sd);
      state->dShell->open();
   }

private:
   static SafePointer<Component> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      label->addStyleClass("heading"_s);
      return(label);
   }

   static void log(SafePointer<StylePlaygroundState> state, const String& line) {
      ++state->dLogged;
      SafePointer<Label> entry = SafePointer<Label>::create(String::format("{}. {}"_s, state->dLogged, line));

      entry->setSecondary(true);
      state->dLog->addChild(0_si, entry);
      while (state->dLog->childCount() > 12_si) {
         (void)state->dLog->removeChildAt(state->dLog->childCount() - 1_si);
      }
   }

   /** Every pilot control, in each state it can be in. */
   static SafePointer<Component> controls(SafePointer<StylePlaygroundState> state) {
      SafePointer<Column>       column  = SafePointer<Column>::create(8.0_sd);
      SafePointer<Row>          buttons = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button>       primary = SafePointer<Button>::create("Primary"_s);
      SafePointer<Button>       named   = SafePointer<Button>::create("#saveButton"_s);
      SafePointer<Button>       off     = SafePointer<Button>::create("Disabled"_s);
      SafePointer<ToggleButton> on      = SafePointer<ToggleButton>::create("Toggle (checked)"_s);

      primary->setPrimary(true);
      primary->addStyleClass("primary"_s);
      named->setStyleId("saveButton"_s);
      if (state->dProbe.isNull()) {
         state->dProbe = named;
      }
      off->setEnabled(false);
      on->setSelected(true);
      buttons->addChild(SafePointer<Button>::create("Button"_s));
      buttons->addChild(primary);
      buttons->addChild(named);
      buttons->addChild(off);
      buttons->addChild(SafePointer<ToggleButton>::create("Toggle"_s));
      buttons->addChild(on);
      column->addChild(buttons);

      SafePointer<Row>      checks  = SafePointer<Row>::create(12.0_sd);
      SafePointer<CheckBox> checked = SafePointer<CheckBox>::create("Checked"_s);
      SafePointer<CheckBox> mixed   = SafePointer<CheckBox>::create("Mixed"_s);
      SafePointer<CheckBox> dimmed  = SafePointer<CheckBox>::create("Disabled"_s);

      checked->setSelected(true);
      mixed->setMixed(true);
      dimmed->setEnabled(false);
      checks->addChild(SafePointer<CheckBox>::create("Unchecked"_s));
      checks->addChild(checked);
      checks->addChild(mixed);
      checks->addChild(dimmed);
      column->addChild(checks);

      SafePointer<Row>       fields   = SafePointer<Row>::create(8.0_sd);
      SafePointer<TextField> editable = SafePointer<TextField>::create();
      SafePointer<TextField> readOnly = SafePointer<TextField>::create();
      SafePointer<TextField> disabled = SafePointer<TextField>::create();

      editable->setText("Editable"_s);
      readOnly->setText("Read-only"_s);
      readOnly->setEditable(false);
      disabled->setText("Disabled"_s);
      disabled->setEnabled(false);
      fields->addChild(editable);
      fields->addChild(readOnly);
      fields->addChild(disabled);
      column->addChild(fields);

      SafePointer<Row>   labels    = SafePointer<Row>::create(12.0_sd);
      SafePointer<Label> secondary = SafePointer<Label>::create("Secondary label"_s);
      SafePointer<Label> heading   = SafePointer<Label>::create("Heading label"_s);

      secondary->setSecondary(true);
      heading->setHeading(true);
      labels->addChild(SafePointer<Label>::create("Label"_s));
      labels->addChild(secondary);
      labels->addChild(heading);
      column->addChild(labels);

      SafePointer<Card> card = SafePointer<Card>::create("Card"_s);

      card->body()->addChild(SafePointer<Label>::create("A card holds a body of its own."_s));
      column->addChild(card);
      column->addChild(popups(state));
      return(column);
   }

   /**
    * A pop-over and a context menu opened from this section. Drawn in the window's popup layer, each is styled as part
    * of the button that opened it: in the subtree section they take the subtree's sheet as its own controls do.
    */
   static SafePointer<Component> popups(SafePointer<StylePlaygroundState> state) {
      SafePointer<Row>    row     = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> popover = SafePointer<Button>::create("Pop-over"_s);
      SafePointer<Button> menu    = SafePointer<Button>::create("Context menu"_s);
      WeakPointer<Button> popoverOpener(popover);
      WeakPointer<Button> menuOpener(menu);

      (void)popover->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                         [state, popoverOpener](SafePointer<Event>) mutable {
            SafePointer<Button> opener = popoverOpener.lock();

            if (opener) {
               SafePointer<Column> body = SafePointer<Column>::create(6.0_sd);

               body->addChild(SafePointer<Label>::create("Styled as part of its opener"_s));
               body->addChild(SafePointer<Button>::create("Inside the pop-over"_s));
               SafePointer<Popover> shown = SafePointer<Popover>::create(SafePointer<Component>(body));

               shown->showAt(SafePointer<Component>(opener), PopoverPlacement::BELOW);
               log(state, "Pop-over opened"_s);
            }
         }));
      (void)menu->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [state, menuOpener](SafePointer<Event>) mutable {
            SafePointer<Button> opener = menuOpener.lock();

            if (opener) {
               SafePointer<Menu> shown = SafePointer<Menu>::create("Context"_s);

               shown->addItem(SafePointer<MenuItem>::create("Copy"_s, Command("playground.copy"_s,
                                                                              Function<void()>([]() {
               }))));
               shown->addItem(SafePointer<MenuItem>::create("Paste"_s, Command("playground.paste"_s,
                                                                               Function<void()>([]() {
               }))));
               // The invoker makes the menu part of the button's subtree for style.
               shown->show(Application::windowContaining(SafePointer<Component>(opener)),
                           opener->localToWindow(Point(0.0_sd, opener->bounds().height())),
                           SafePointer<Component>(opener));
               log(state, "Context menu opened"_s);
            }
         }));
      row->addChild(popover);
      row->addChild(menu);
      return(row);
   }

   static SafePointer<Component> presets(SafePointer<StylePlaygroundState> state) {
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);

      row->addChild(preset(state, "No sheet"_s, String::EMPTY));
      row->addChild(preset(state, "Brand tokens"_s,
                           ".scoped, Column { --accent: #db2777; --accent-hover: #be185d; --accent-pressed: #9d174d }"_s));
      row->addChild(preset(state, "Rounded and roomy"_s,
                           "Button { border-radius: 16px; padding: 6px 20px } Card { border-radius: 18px; padding: 24px }"
                           "TextField { border-radius: 10px }"_s));
      row->addChild(preset(state, "States"_s,
                           "Button:hover { background-color: #fde68a } Button:active { background-color: #f59e0b }"
                           "Button:disabled { opacity: 0.4 } ToggleButton:checked { background-color: #059669 }"
                           "CheckBox:indeterminate { accent-color: #dc2626 } TextField:read-only { color: #6b7280 }"_s));
      row->addChild(preset(state, "Variables and em"_s,
                           "Column { --gap: 0.75em; --ink: #0f766e } Label { color: var(--ink); font-size: 15px }"
                           "Button { padding: var(--gap) 1.5em; font-size: 1.1em; border-radius: var(--gap) }"_s));
      row->addChild(preset(state, "Logical padding"_s,
                           "Button { padding-inline-start: 28px; padding-inline-end: 4px }\n"
                           "TextField { padding-inline-start: 28px; padding-inline-end: 4px }"_s));
      // A type selector follows the class hierarchy: Button reaches ToggleButton and CheckBox, and the later,
      // equally specific ToggleButton rule wins for toggles.
      row->addChild(preset(state, "Base and derived types"_s,
                           "Button { border-radius: 16px; background-color: #e0e7ff }\n"
                           "ToggleButton { border-radius: 4px }\n"
                           "ToggleButton:checked { background-color: #3730a3; color: #ffffff }\n"
                           "/* A CheckBox is a ToggleButton too: give its caption back its ink. */\n"
                           "CheckBox:checked { color: #1e3a8a }\n"
                           "Control { color: #1e3a8a }\n"
                           "Control:disabled { color: #9ca3af }\n"_s));
      row->addChild(preset(state, "Field padding"_s,
                           "TextField { padding: 12px 24px; border-radius: 10px }"_s));
      row->addChild(preset(state, "Errors"_s,
                           "Button { colour: red; color: notacolor; border-radius: 4px } Label + Button { color: red }"
                           "@media print { Button { color: red } } Button { color: var(--undefined) }"_s));
      row->addChild(action(state, "Subtree sheet on/off"_s, Function<void()>([state]() mutable {
            if (state->dSubtree.isNull()) {
               state->dSubtree = StyleSheet::parse("Button { border-radius: 2px; border-color: #2563eb; border-width: 2px }"_s);
               state->dScoped->addStyleSheet(state->dSubtree);
               log(state, "Subtree sheet installed on the scoped column"_s);
               state->dShell->setStatusText("Subtree sheet installed on the scoped column"_s);
            } else {
               (void)state->dScoped->removeStyleSheet(state->dSubtree);
               state->dSubtree = StyleSheet(null);
               log(state, "Subtree sheet removed"_s);
               state->dShell->setStatusText("Subtree sheet removed"_s);
            }
         })));
      row->addChild(action(state, "Right to left"_s, Function<void()>([state]() mutable {
            const sbool rtl = Application::layoutDirection() == LayoutDirection::RIGHT_TO_LEFT;

            Application::setLayoutDirection(rtl ? LayoutDirection::LEFT_TO_RIGHT : LayoutDirection::RIGHT_TO_LEFT);
            log(state, rtl ? "Left to right"_s : "Right to left: logical paddings follow"_s);
         })));
      row->addChild(action(state, "High contrast"_s, Function<void()>([state]() mutable {
            const sbool on = ThemeManager::mode() == ThemeMode::HIGH_CONTRAST;

            ThemeManager::setMode(on ? ThemeMode::SYSTEM : ThemeMode::HIGH_CONTRAST);
            log(state, on ? "Theme follows the system"_s : "High contrast: sheet colours are ignored, sizes stay"_s);
         })));
      row->addChild(action(state, "Reset"_s, Function<void()>([state]() mutable {
            install(state, String::EMPTY);
            if (!state->dSubtree.isNull()) {
               (void)state->dScoped->removeStyleSheet(state->dSubtree);
               state->dSubtree = StyleSheet(null);
            }
            Application::setLayoutDirection(LayoutDirection::INHERIT);
            ThemeManager::setMode(ThemeMode::SYSTEM);
            log(state, "Reset: no sheet, the system theme, the language's direction"_s);
         })));
      return(row);
   }

   static SafePointer<Component> preset(SafePointer<StylePlaygroundState> state, const String& caption,
                                        const String& text) {
      return(action(state, caption, Function<void()>([state, caption, text]() mutable {
            state->dEditor->setText(text);
            install(state, text);
            log(state, "Preset: "_s + caption);
         })));
   }

   static SafePointer<Component> action(SafePointer<StylePlaygroundState>, const String& caption,
                                        Function<void()> run) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      (void)button->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([run](SafePointer<Event>) mutable {
            run.apply();
         }));
      return(button);
   }

   static SafePointer<Component> applyRow(SafePointer<StylePlaygroundState> state) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      row->addChild(action(state, "Apply sheet"_s, Function<void()>([state]() mutable {
            install(state, state->dEditor->text());
         })));
      row->addChild(action(state, "Validate strictly"_s, Function<void()>([state]() mutable {
            const Array<StyleDiagnostic> found = StyleSheet::validate(state->dEditor->text());

            log(state, String::format("Strict validation: {} error(s)"_s, found.length()));
            for (sint i = 0_si; i < found.length(); ++i) {
               log(state, found[i].toString());
            }
         })));
      return(row);
   }

   /** Installs @p text as the one application-wide sheet, or none when it is empty, and reports what it dropped. */
   static void install(SafePointer<StylePlaygroundState> state, const String& text) {
      if (!state->dApplied.isNull()) {
         (void)Application::removeStyleSheet(state->dApplied);
         state->dApplied = StyleSheet(null);
      }
      if (text.trim().isEmpty()) {
         state->dShell->setStatusText("No sheet installed: every control paints with its theme tokens"_s);
         return;
      }
      try {
         state->dApplied = StyleSheet::parse(text);
         Application::addStyleSheet(state->dApplied);
         state->dShell->setStatusText(String::format("Sheet installed: {} rule(s), {} diagnostic(s)"_s,
                                                     state->dApplied.ruleCount(),
                                                     state->dApplied.diagnostics().length()));
         for (sint i = 0_si; i < state->dApplied.diagnostics().length(); ++i) {
            log(state, "parse: "_s + state->dApplied.diagnostics()[i].toString());
         }
         // The other channel: what computing one component's style found (var() failures, unsupported properties).
         const Array<StyleDiagnostic> computed = state->dProbe->computedStyle().diagnostics();

         for (sint i = 0_si; i < computed.length(); ++i) {
            log(state, "computed on #saveButton: "_s + computed[i].toString());
         }
      } catch (const StyleSheetException& refused) {
         log(state, refused.getMessage());
      }
   }
};
} // namespace com::example::ui::theming

SRISHTI_UI_MAIN(com::example::ui::theming::StylePlayground)
