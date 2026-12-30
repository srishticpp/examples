// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// CountStep: an undo command that carries its change, so a replay from any row of the history sets the counter.
#include "com/example/ui/windows/CountStep.hpp"

namespace com::example::ui::windows {

CountStep::CountStep(WeakPointer<Label> label, SafePointer<sint> counter, sint from, sint to)
   : Object(), UndoCommand(), mData(SafePointer<Data>::create()) {
   mData->dLabel   = label;
   mData->dCounter = counter;
   mData->dFrom    = from;
   mData->dTo      = to;
}

sbool CountStep::redo() {
   return(show(mData->dTo));
}

sbool CountStep::undo() {
   return(show(mData->dFrom));
}

String CountStep::text() const {
   return(String::format("Count {} -> {}"_s, mData->dFrom, mData->dTo));
}

sbool CountStep::show(sint value) {
   SafePointer<Label> label = mData->dLabel.lock();

   if (!label) {
      return(false);
   }
   // The counter itself follows the step, however it was reached: a row clicked in the history walks the stack
   // with no button pressed, and the next step must start from where that left it.
   mData->dCounter.get() = value;
   label->setText(String::format("Counter: {}"_s, value));
   return(true);
}
} // namespace com::example::ui::windows
