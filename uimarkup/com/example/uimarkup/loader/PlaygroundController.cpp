// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the markup playground.
 */
#include "com/example/uimarkup/loader/PlaygroundController.hpp"

#include "com/srishticpp/ui/accessibility/AccessibleAction.hpp"
#include "com/srishticpp/ui/control/Label.hpp"

namespace com::example::uimarkup::loader {
using com::srishticpp::ui::Component;
using com::srishticpp::ui::accessibility::AccessibleAction;
using com::srishticpp::ui::control::Label;

namespace {
/// The log keeps the newest lines; the oldest is removed when another arrives.
constexpr sint LOG_LINES = 8_si;
} // namespace

struct PlaygroundController::Data {
   SafePointer<Column> dLog { null };
   SafePointer<Button> dOptional { null };
   sint                dEvents { 0_si };
};

PlaygroundController::PlaygroundController() : mData(SafePointer<Data>::create()) {
}

SafePointer<Column> PlaygroundController::log() const {
   return(mData->dLog);
}

SafePointer<Button> PlaygroundController::optional() const {
   return(mData->dOptional);
}

void PlaygroundController::setLog(SafePointer<Column> log) {
   mData->dLog = log;
}

void PlaygroundController::setOptional(SafePointer<Button> optional) {
   mData->dOptional = optional;
}

void PlaygroundController::save() {
   append("onAction #save"_s);
}

void PlaygroundController::cancelled(SafePointer<ActionEvent> event) {
   append(String::format("onAction #cancelled, command \"{}\""_s, event->commandId()));
}

void PlaygroundController::optionalPressed() {
   append("onAction #optionalPressed"_s);
}

void PlaygroundController::fireOptional(SafePointer<Event> event) {
   (void)event;
   append("fire() on Optional, from code:"_s);
   mData->dOptional->fire();
}

void PlaygroundController::pressOptionalAccessibly() {
   const sbool pressed = mData->dOptional->performAccessibleAction(AccessibleAction::PRESS);

   append(pressed ? "Accessible press on Optional: accepted"_s : "Accessible press on Optional: refused (disabled)"_s);
}

void PlaygroundController::toggle() {
   const sbool enabled = !mData->dOptional->isEnabled();

   mData->dOptional->setEnabled(enabled);
   append(enabled ? "Optional enabled"_s : "Optional disabled: pressing it now calls nothing"_s);
}

void PlaygroundController::areaPressed(SafePointer<ActionEvent> event) {
   append(String::format("onAction #areaPressed, command \"{}\""_s, event->commandId()));
}

void PlaygroundController::reset() {
   for (const SafePointer<Component>& line : mData->dLog->children()) {
      (void)mData->dLog->removeChild(line);
   }
   mData->dEvents = 0_si;
   mData->dOptional->setEnabled(true);
   append("Reset"_s);
}

void PlaygroundController::initialize(const LoadedUi& loaded) {
   append(String::format("Initialized: {} ids, controller created by the loader"_s, loaded.ids().length()));
}

void PlaygroundController::append(const String& line) {
   Data& data = mData.get();

   ++data.dEvents;
   if (data.dLog->childCount() >= LOG_LINES) {
      (void)data.dLog->removeChild(data.dLog->children()[0_si]);
   }
   data.dLog->addChild(SafePointer<Component>(SafePointer<Label>::create(String::format("{}. {}"_s, data.dEvents,
                                                                                        line))));
}
} // namespace com::example::uimarkup::loader
