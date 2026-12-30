// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// CountStep: replaying the counter's step forwards and backwards.
#include "com/example/ui/undo/CountStep.hpp"

namespace com::example::ui::undo {

CountStep::CountStep(WeakPointer<Label> label, sint from, sint to)
   : Object(), UndoCommand(), mData(SafePointer<Data>::create()) {
   mData->dLabel = label;
   mData->dFrom  = from;
   mData->dTo    = to;
}

sbool CountStep::redo() {
   return(show(mData->dTo));
}

sbool CountStep::undo() {
   return(show(mData->dFrom));
}

String CountStep::text() const {
   return(String::format("count to {}"_s, mData->dTo));
}

sbool CountStep::show(sint value) {
   SafePointer<Label> label = mData->dLabel.lock();

   if (!label) {
      return(false);
   }
   label->setText(String::valueOf(value));
   return(true);
}
} // namespace com::example::ui::undo
