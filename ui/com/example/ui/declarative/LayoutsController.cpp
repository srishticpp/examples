// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LayoutsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's layouts page controller.
 */

#include "com/example/ui/declarative/LayoutsController.hpp"
#include "com/example/ui/declarative/LayoutsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/Chip.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/layout/LayoutParameters.hpp"
#include "com/srishticpp/ui/layout/SplitLayout.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::Chip;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::layout::LayoutParameters;
using com::srishticpp::ui::layout::SplitLayout;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::Theme;
using com::srishticpp::ui::theme::ThemeManager;

const sint LayoutsController::LOG_LINES = 6_si;
const sint LayoutsController::THEMES    = 3_si;

struct LayoutsController::Data {
   SafePointer<Grid>                     dLayouts { null };
   SafePointer<WrapLayout>               dWrap { null };
   SafePointer<Column>                   dLog { null };
   StyleSheet                            dSheet { StyleSheet::parse(LayoutsPage::styleSheet()) };
   sbool                                 dSheetOn { false };
   sint                                  dTheme { -1_si }; // -1: the system's theme
   sint                                  dEvents { 0_si };
   sint                                  dChips { 0_si }; // the wrap's chips as the document made them
   sint                                  dAdded { 0_si };
   /// Every split pane and the parameters the document gave it -- its weight and its fold -- for Reset to put back.
   DynamicArray<SafePointer<Component> > dPanes;
   DynamicArray<LayoutParameters>        dPaneParameters;
};

LayoutsController::LayoutsController() : mData(SafePointer<Data>::create()) {
}

SafePointer<Grid> LayoutsController::layouts() const {
   return(mData->dLayouts);
}

void LayoutsController::setLayouts(SafePointer<Grid> layouts) {
   mData->dLayouts = layouts;
}

SafePointer<WrapLayout> LayoutsController::wrap() const {
   return(mData->dWrap);
}

void LayoutsController::setWrap(SafePointer<WrapLayout> wrap) {
   mData->dWrap = wrap;
}

SafePointer<Column> LayoutsController::log() const {
   return(mData->dLog);
}

void LayoutsController::setLog(SafePointer<Column> log) {
   mData->dLog = log;
}

void LayoutsController::acted(SafePointer<ActionEvent> event) {
   const SafePointer<Component> target = event->target();
   const SafePointer<Button>    button = Class::tryCast<Button>(target);
   const String name = target ? target->getClass().getSimpleName() : "?"_s;
   const String text = button ? button->text() : String::EMPTY;

   append(target ? String::format("{} \"{}\" at {}"_s, name, text, target->bounds()) :
          String::format("{} \"{}\""_s, name, text));
}

void LayoutsController::addChip() {
   const sint added = ++mData->dAdded;

   mData->dWrap->addChild(SafePointer<Component>(SafePointer<Chip>::create(String::format("Added {}"_s, added))));
   append(String::format("Chip {} added to the wrap from code"_s, added));
}

void LayoutsController::toggleDirection() {
   const sbool rightToLeft = mData->dLayouts->layoutDirection() != LayoutDirection::RIGHT_TO_LEFT;

   mData->dLayouts->setLayoutDirection(rightToLeft ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::INHERIT);
   append(rightToLeft ? "Layouts right to left"_s : "Layouts in the application's direction"_s);
}

void LayoutsController::nextTheme() {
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

void LayoutsController::toggleStyleSheet() {
   Data& data = mData.get();

   data.dSheetOn = !data.dSheetOn;
   if (data.dSheetOn) {
      Application::addStyleSheet(data.dSheet);
   } else {
      (void)Application::removeStyleSheet(data.dSheet);
   }
   append(data.dSheetOn ? "Style sheet installed: the split's seam and the required mark take its colours"_s :
          "Style sheet removed: every layout paints with the theme"_s);
}

void LayoutsController::toggleEnabled() {
   const sbool enabled = !mData->dLayouts->isEnabled();

   mData->dLayouts->setEnabled(enabled);
   append(enabled ? "Layouts enabled"_s : "Layouts disabled: every control in them refuses the pointer and the keys"_s);
}

void LayoutsController::reset() {
   Data& data = mData.get();

   while (data.dWrap->childCount() > data.dChips) {
      (void)data.dWrap->removeChildAt(data.dWrap->childCount() - 1_si);
   }
   data.dAdded = 0_si;
   // The splits as the document opened them: each pane's weight and fold, which a reader's drags and folds change.
   for (sint index = 0_si; index < data.dPanes.size(); ++index) {
      SafePointer<Component> pane = data.dPanes[index];

      pane->setLayoutParameters(data.dPaneParameters[index]);
   }
   data.dLayouts->setEnabled(true);
   data.dLayouts->setLayoutDirection(LayoutDirection::INHERIT);
   data.dTheme = -1_si;
   ThemeManager::clearOverride();
   if (!data.dSheetOn) {
      data.dSheetOn = true;
      Application::addStyleSheet(data.dSheet);
   }
   while (data.dLog->childCount() > 0_si) {
      (void)data.dLog->removeChildAt(0_si);
   }
   data.dEvents = 0_si;
   append("Reset"_s);
}

void LayoutsController::collectPanes(const SafePointer<Component>& root, DynamicArray<SafePointer<Component> >& panes,
                                     DynamicArray<LayoutParameters>& parameters) {
   const SafePointer<Container> container = Class::tryCast<Container>(root);

   if (container.isNull()) {
      return;
   }
   const sbool split = !Class::tryCast<SplitLayout>(root).isNull();

   for (const SafePointer<Component>& child : container->children()) {
      if (split) {
         panes.add(child);
         parameters.add(child->layoutParameters());
      }
      collectPanes(child, panes, parameters);
   }
}

void LayoutsController::splitChanged(SafePointer<ValueEvent> event) {
   append(String::format("Split rearranged by the reader: {} -> {}"_s, event->oldValue(), event->newValue()));
}

void LayoutsController::closing() {
   Data& data = mData.get();

   if (data.dSheetOn) {
      data.dSheetOn = false;
      (void)Application::removeStyleSheet(data.dSheet);
   }
}

void LayoutsController::initialize(const LoadedUi& loaded) {
   Data& data = mData.get();

   data.dChips = data.dWrap->childCount();
   collectPanes(loaded.component(), data.dPanes, data.dPaneParameters);
   data.dSheetOn = true;
   Application::addStyleSheet(data.dSheet);
   append(String::format("Initialized: {} ids, {} chips in the wrap"_s, loaded.ids().length(), data.dChips));
}

void LayoutsController::append(const String& line) {
   Data& data = mData.get();

   ++data.dEvents;
   if (data.dLog->childCount() >= LOG_LINES) {
      (void)data.dLog->removeChildAt(0_si);
   }
   data.dLog->addChild(SafePointer<Component>(SafePointer<Label>::create(String::format("{}. {}"_s, data.dEvents,
                                                                                        line))));
}
} // namespace com::example::ui::declarative
