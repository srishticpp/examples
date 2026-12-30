// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ButtonFamilyController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's button-family page controller.
 */

#include "com/example/ui/declarative/ButtonFamilyController.hpp"
#include "com/example/ui/declarative/ButtonFamilyPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/control/Hyperlink.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/ToggleButton.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::Hyperlink;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::ToggleButton;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::Theme;
using com::srishticpp::ui::theme::ThemeManager;

const sint ButtonFamilyController::LOG_LINES = 8_si;
const sint ButtonFamilyController::THEMES    = 3_si;

struct ButtonFamilyController::Initial {
   SafePointer<ToggleButton> dToggle;
   SafePointer<Hyperlink>    dLink;
   sbool                     dOn;
};

void ButtonFamilyController::record(const SafePointer<Component>& root, DynamicArray<Initial>& out) {
   const SafePointer<ToggleButton> toggle = Class::tryCast<ToggleButton>(root);
   const SafePointer<Hyperlink>    link   = Class::tryCast<Hyperlink>(root);

   if (toggle) {
      out.add(Initial { toggle, SafePointer<Hyperlink>(null), toggle->isSelected() });
   } else if (link) {
      out.add(Initial { SafePointer<ToggleButton>(null), link, link->isVisited() });
   }
   const SafePointer<Container> container = Class::tryCast<Container>(root);

   if (container) {
      for (const SafePointer<Component>& child : container->children()) {
         record(child, out);
      }
   }
}

struct ButtonFamilyController::Data {
   Property<sbool>       dWifi { true };
   SafePointer<Column>   dMatrix { null };
   SafePointer<Column>   dLog { null };
   DynamicArray<Initial> dInitial;
   StyleSheet            dSheet { StyleSheet::parse(ButtonFamilyPage::styleSheet()) };
   sbool                 dSheetOn { false };
   sint                  dTheme { -1_si };   // -1: the system's theme
   sint                  dEvents { 0_si };
   sint                  dCopies { 0_si };
};

ButtonFamilyController::ButtonFamilyController() : mData(SafePointer<Data>::create()) {
}

Property<sbool> ButtonFamilyController::wifiProperty() {
   return(mData->dWifi);
}

SafePointer<Column> ButtonFamilyController::matrix() const {
   return(mData->dMatrix);
}

void ButtonFamilyController::setMatrix(SafePointer<Column> matrix) {
   mData->dMatrix = matrix;
}

SafePointer<Column> ButtonFamilyController::log() const {
   return(mData->dLog);
}

void ButtonFamilyController::setLog(SafePointer<Column> log) {
   mData->dLog = log;
}

void ButtonFamilyController::acted(SafePointer<ActionEvent> event) {
   const SafePointer<Component>    target = event->target();
   const SafePointer<ToggleButton> toggle = Class::tryCast<ToggleButton>(target);
   const SafePointer<Button>       button = Class::tryCast<Button>(target);
   const String name = target ? target->getClass().getSimpleName() : "?"_s;
   const String text = button ? button->text() : String::EMPTY;
   String       line = String::format("{} \"{}\" command \"{}\""_s, name, text,
                                      event->commandId());

   if (toggle) {
      line = line + (toggle->isSelected() ? ", on"_s : ", off"_s);
   }
   append(line);
}

void ButtonFamilyController::followed(SafePointer<ActionEvent> event) {
   const SafePointer<Hyperlink> link = Class::tryCast<Hyperlink>(event->target());

   // Consumed, so the link opens no browser: the playground shows the activation and the visited state only.
   event->consume();
   append(String::format("Hyperlink \"{}\" followed: {}"_s, link ? link->text() : "?"_s, link ? link->url() : "?"_s));
}

String ButtonFamilyController::currentKey() {
   const sint copy = ++mData->dCopies;

   append(String::format("contentSupplier #currentKey answered key {}"_s, copy));
   return(String::format("ssh-ed25519 AAAA-playground-{}"_s, copy));
}

void ButtonFamilyController::toggleDirection() {
   const sbool rightToLeft = mData->dMatrix->layoutDirection() != LayoutDirection::RIGHT_TO_LEFT;

   mData->dMatrix->setLayoutDirection(rightToLeft ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::INHERIT);
   append(rightToLeft ? "Matrix right to left"_s : "Matrix in the application's direction"_s);
}

void ButtonFamilyController::nextTheme() {
   Data& data = mData.get();

   data.dTheme = data.dTheme + 1_si >= THEMES ? -1_si : data.dTheme + 1_si;
   if (data.dTheme == 0_si) {
      ThemeManager::setTheme(Theme::light());
      append("Theme: light"_s);
   } else if (data.dTheme == 1_si) {
      ThemeManager::setTheme(Theme::dark());
      append("Theme: dark"_s);
   } else if (data.dTheme == 2_si) {
      ThemeManager::setTheme(Theme::highContrast());
      append("Theme: high contrast"_s);
   } else {
      ThemeManager::clearOverride();
      append("Theme: the system's"_s);
   }
}

void ButtonFamilyController::toggleStyleSheet() {
   Data& data = mData.get();

   data.dSheetOn = !data.dSheetOn;
   if (data.dSheetOn) {
      Application::addStyleSheet(data.dSheet);
   } else {
      (void)Application::removeStyleSheet(data.dSheet);
   }
   append(data.dSheetOn ? "Style sheet installed: the Styled column and :checked, :link, :visited rules apply"_s :
          "Style sheet removed: every control paints with the theme"_s);
}

void ButtonFamilyController::toggleEnabled() {
   const sbool enabled = !mData->dMatrix->isEnabled();

   mData->dMatrix->setEnabled(enabled);
   append(enabled ? "Matrix enabled"_s : "Matrix disabled: every control in it refuses the pointer and the keys"_s);
}

void ButtonFamilyController::flipWifi() {
   mData->dWifi.set(!mData->dWifi.get());
   append(mData->dWifi.get() ? "wifi set on from code"_s : "wifi set off from code"_s);
}

void ButtonFamilyController::reset() {
   Data& data = mData.get();

   for (sint i = 0_si; i < data.dInitial.size(); ++i) {
      // A copy of the handles: a SafePointer is deep-const, and the controls are changed through them.
      SafePointer<ToggleButton> toggle = data.dInitial[i].dToggle;
      SafePointer<Hyperlink>    link   = data.dInitial[i].dLink;
      const sbool on = data.dInitial[i].dOn;

      if (toggle) {
         // One that follows a source one way refuses a change: wifi, set back below, puts it right.
         if (!toggle->selectedProperty().isBound()) {
            toggle->setSelected(on);
         }
      } else {
         link->setVisited(on);
      }
   }
   data.dWifi.set(true);
   data.dMatrix->setEnabled(true);
   data.dMatrix->setLayoutDirection(LayoutDirection::INHERIT);
   data.dTheme = -1_si;
   ThemeManager::clearOverride();
   if (!data.dSheetOn) {
      data.dSheetOn = true;
      Application::addStyleSheet(data.dSheet);
   }
   for (const SafePointer<Component>& line : data.dLog->children()) {
      (void)data.dLog->removeChild(line);
   }
   data.dEvents = 0_si;
   data.dCopies = 0_si;
   append("Reset"_s);
}

void ButtonFamilyController::initialize(const LoadedUi& loaded) {
   Data& data = mData.get();

   record(SafePointer<Component>(data.dMatrix), data.dInitial);
   data.dSheetOn = true;
   Application::addStyleSheet(data.dSheet);
   append(String::format("Initialized: {} ids, {} controls recorded for Reset"_s, loaded.ids().length(),
                         data.dInitial.size()));
}

void ButtonFamilyController::append(const String& line) {
   Data& data = mData.get();

   ++data.dEvents;
   if (data.dLog->childCount() >= LOG_LINES) {
      (void)data.dLog->removeChild(data.dLog->children()[0_si]);
   }
   data.dLog->addChild(SafePointer<Component>(SafePointer<Label>::create(String::format("{}. {}"_s, data.dEvents,
                                                                                        line))));
}
} // namespace com::example::ui::declarative
