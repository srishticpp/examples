// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of Log; Log.hpp says what it is for.
#include "com/example/ui/controls/Log.hpp"

namespace com::example::ui::controls {

struct Log::Data {
   SafePointer<Label>   dLabel;
   DynamicArray<String> dLines;
};

Log::Log() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

Log::Log(snull) : DefaultObject(null), mData(null) {
}

Log::~Log() = default;

sbool Log::isNull() const {
   return(!mData);
}

SafePointer<Label> Log::getLabel() const {
   return(mData->dLabel);
}

void Log::setLabel(SafePointer<Label> value) {
   mData->dLabel = value;
}

void Log::note(const String& line) {
   mData->dLines.add(line);
   String text = String::EMPTY;

   for (sint i = mData->dLines.size() - 1_si, shown = 0_si; i >= 0_si && shown < 4_si; --i, ++shown) {
      text = text + (shown > 0_si ? "   |   "_s : String::EMPTY) + mData->dLines[i];
   }
   mData->dLabel->setText(text);
}
} // namespace com::example::ui::controls
