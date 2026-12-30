// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundBench.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: What every page of the declarative playground does the same way: the bar's switches, the event log
 *              and Reset.
 */

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/animation/Animator.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/layout/Stack.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::animation::Animator;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::layout::Stack;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::Theme;
using com::srishticpp::ui::theme::ThemeManager;

const sint PlaygroundBench::LOG_LINES = 4_si;

struct PlaygroundBench::Data {
   SafePointer<Column>             dMatrix { null };
   SafePointer<Column>             dLog { null };
   DynamicArray<Function<void()> > dRestore;
   StyleSheet                      dSheet { null };
   sbool                           dSheetOn { false };
   sint                            dTheme { -1_si };   // -1: the system's theme
   sint                            dEvents { 0_si };
   sbool                           dReducedMotion { false };   // the bench's override is set
   WeakPointer<Object>             dSelf;                      // the controller, as the load holds it
};

PlaygroundBench::PlaygroundBench(const String& styleSheet) : mData(SafePointer<Data>::create()) {
   mData->dSheet = StyleSheet::parse(styleSheet);
}

PlaygroundBench::~PlaygroundBench() = default;

SafePointer<Column> PlaygroundBench::matrix() const {
   return(mData->dMatrix);
}

void PlaygroundBench::setMatrix(SafePointer<Column> matrix) {
   mData->dMatrix = matrix;
}

SafePointer<Column> PlaygroundBench::log() const {
   return(mData->dLog);
}

void PlaygroundBench::setLog(SafePointer<Column> log) {
   mData->dLog = log;
}

void PlaygroundBench::valueChanged(SafePointer<ValueEvent> event) {
   const SafePointer<Component> target = event->target();

   append(String::format("{} value \"{}\" -> \"{}\""_s, target ? target->getClass().getSimpleName() : "?"_s,
                         event->oldValue(), event->newValue()));
}

void PlaygroundBench::acted(SafePointer<ActionEvent> event) {
   const SafePointer<Component> target = event->target();

   append(String::format("{} action, command \"{}\""_s, target ? target->getClass().getSimpleName() : "?"_s,
                         event->commandId()));
}

void PlaygroundBench::toggleDirection() {
   const sbool rightToLeft = mData->dMatrix->layoutDirection() != LayoutDirection::RIGHT_TO_LEFT;

   mData->dMatrix->setLayoutDirection(rightToLeft ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::INHERIT);
   append(rightToLeft ? "Matrix right to left"_s : "Matrix in the application's direction"_s);
}

void PlaygroundBench::nextTheme() {
   Data& data = mData.get();

   data.dTheme = data.dTheme + 1_si >= 3_si ? -1_si : data.dTheme + 1_si;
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

void PlaygroundBench::toggleStyleSheet() {
   Data& data = mData.get();

   data.dSheetOn = !data.dSheetOn;
   if (data.dSheetOn) {
      Application::addStyleSheet(data.dSheet);
   } else {
      (void)Application::removeStyleSheet(data.dSheet);
   }
   append(data.dSheetOn ? "Style sheet installed: the Styled columns apply"_s :
          "Style sheet removed: every control paints with the theme"_s);
}

void PlaygroundBench::toggleEnabled() {
   const sbool enabled = !mData->dMatrix->isEnabled();

   mData->dMatrix->setEnabled(enabled);
   append(enabled ? "Matrix enabled"_s : "Matrix disabled: every control in it refuses the pointer and the keys"_s);
}

void PlaygroundBench::toggleReducedMotion() {
   Data& data = mData.get();

   data.dReducedMotion = !data.dReducedMotion;
   if (data.dReducedMotion) {
      Animator::instance().setMotionReduced(true);
   } else {
      Animator::instance().followDesktopMotion();
   }
   append(String::format("Reduced motion {}: motion is {}"_s, data.dReducedMotion ? "on"_s : "off, as the desktop says"_s,
                         Animator::instance().isMotionReduced() ? "reduced"_s : "full"_s));
}

void PlaygroundBench::reset() {
   Data& data = mData.get();

   resetValues();
   for (sint i = 0_si; i < data.dRestore.size(); ++i) {
      Function<void()> restore = data.dRestore[i];

      restore.apply();
   }
   data.dMatrix->setEnabled(true);
   data.dMatrix->setLayoutDirection(LayoutDirection::INHERIT);
   data.dTheme = -1_si;
   ThemeManager::clearOverride();
   if (data.dReducedMotion) {
      data.dReducedMotion = false;
      Animator::instance().followDesktopMotion();
   }
   if (!data.dSheetOn) {
      data.dSheetOn = true;
      Application::addStyleSheet(data.dSheet);
   }
   for (const SafePointer<Component>& line : data.dLog->children()) {
      (void)data.dLog->removeChild(line);
   }
   data.dEvents = 0_si;
   append("Reset"_s);
}

void PlaygroundBench::closing() {
   Data& data = mData.get();

   if (data.dSheetOn) {
      data.dSheetOn = false;
      (void)Application::removeStyleSheet(data.dSheet);
   }
   if (data.dReducedMotion) {
      data.dReducedMotion = false;
      Animator::instance().followDesktopMotion();
   }
}

void PlaygroundBench::initialize(const LoadedUi& loaded) {
   Data& data = mData.get();

   data.dSelf = WeakPointer<Object>(loaded.controller());
   reserveLogRoom();
   recordTree(SafePointer<Component>(data.dMatrix), data.dRestore);
   data.dSheetOn = true;
   Application::addStyleSheet(data.dSheet);
   append(String::format("Initialized: {} ids, {} controls recorded for Reset"_s, loaded.ids().length(),
                         data.dRestore.size()));
}

void PlaygroundBench::reserveLogRoom() {
   SafePointer<Column>    log    = mData->dLog;
   SafePointer<Container> parent = log->parent();

   if (!parent) {
      return;
   }
   sint index = 0_si;

   while (parent->childAt(index).getPointer() != log.getPointer()) {
      ++index;
   }
   // Blank lines behind the log, as many as it ever holds: the two together are as tall with one event as with many.
   SafePointer<Column> room  = SafePointer<Column>::create(log->spacing());
   SafePointer<Stack>  stack = SafePointer<Stack>::create();

   for (sint i = 0_si; i < LOG_LINES; ++i) {
      room->addChild(SafePointer<Component>(SafePointer<Label>::create(" "_s)));
   }
   (void)parent->removeChild(SafePointer<Component>(log));
   stack->addChild(SafePointer<Component>(room));
   stack->addChild(SafePointer<Component>(log));
   parent->addChild(index, SafePointer<Component>(stack));
}

SafePointer<Object> PlaygroundBench::self() const {
   return(mData->dSelf.lock());
}

void PlaygroundBench::record(const SafePointer<Component>&, DynamicArray<Function<void()> >&) {
}

void PlaygroundBench::resetValues() {
}

void PlaygroundBench::recordTree(const SafePointer<Component>& root, DynamicArray<Function<void()> >& out) {
   record(root, out);
   const SafePointer<Container> container = Class::tryCast<Container>(root);

   if (container) {
      for (const SafePointer<Component>& child : container->children()) {
         recordTree(child, out);
      }
   }
}

void PlaygroundBench::append(const String& line) {
   Data& data = mData.get();

   ++data.dEvents;
   if (data.dLog->childCount() >= LOG_LINES) {
      (void)data.dLog->removeChild(data.dLog->children()[0_si]);
   }
   data.dLog->addChild(SafePointer<Component>(SafePointer<Label>::create(String::format("{}. {}"_s, data.dEvents,
                                                                                        line))));
}
} // namespace com::example::ui::declarative
