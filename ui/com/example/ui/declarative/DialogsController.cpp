// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DialogsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of each dialog document the windows page loads and shows.
 */

#include "com/example/ui/declarative/DialogsController.hpp"

namespace com::example::ui::declarative {
struct DialogsController::Data {
   Function<void(String)> dLog;
};

DialogsController::DialogsController() : mData(SafePointer<Data>::create()) {
}

void DialogsController::setLog(Function<void(String)> log) {
   mData->dLog = log;
}

void DialogsController::note(const String& line) {
   if (!mData->dLog.isNull()) {
      mData->dLog.apply(line);
   }
}

void DialogsController::answered(DialogResult result) {
   note(String::format("Completed: {}"_s, result.isDismissed() ? "dismissed"_s : result.actionId()));
}

void DialogsController::inputAnswered(InputDialogResult result) {
   note(result.isAccepted() ? String::format("Input: {}"_s, result.text()) : "Input: cancelled"_s);
}

void DialogsController::colorAnswered(ColorDialogResult result) {
   note(result.isAccepted() ? String::format("Colour: {}"_s, result.color()) : "Colour: cancelled"_s);
}

void DialogsController::fontAnswered(FontDialogResult result) {
   note(result.isAccepted() ? String::format("Font: {}"_s, result.font()) : "Font: cancelled"_s);
}

void DialogsController::pageTurned(sint page) {
   note(String::format("Wizard page: {}"_s, page));
}

void DialogsController::acted(SafePointer<ActionEvent>) {
   note("Toast action"_s);
}
} // namespace com::example::ui::declarative
