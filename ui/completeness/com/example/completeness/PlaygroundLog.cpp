// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/completeness/PlaygroundLog.hpp"

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Objects.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

namespace com::example::completeness {
using com::srishticpp::ui::control::Label;

struct PlaygroundLog::Data {
   SafePointer<Label>   dLabel = SafePointer<Label>::create("Events appear here"_s);
   DynamicArray<String> dLines;
};

PlaygroundLog::PlaygroundLog() : mData(SafePointer<Data>::create()) {
   mData->dLabel->setSecondary(true);
}

PlaygroundLog::PlaygroundLog(snull) : Object(null), mData(null) {
}

void PlaygroundLog::note(const String& line) {
   mData->dLines.add(line);
   StringBuilder text;

   for (sint i = mData->dLines.size() - 1_si, shown = 0_si; i >= 0_si && shown < 4_si; --i, ++shown) {
      text.append(shown > 0_si ? "   |   "_s : String::EMPTY).append(mData->dLines[i]);
   }
   mData->dLabel->setText(text.toString());
}

SafePointer<Label> PlaygroundLog::label() const {
   return(mData->dLabel);
}

sbool PlaygroundLog::equals(const Object& other) const {
   const PlaygroundLog *that = Objects::getEqualsPointer(this, other);

   return(that != null && mData.getPointer() == that->mData.getPointer());
}

HashCode PlaygroundLog::hashCode() const {
   return(isNull() ? HashCode::ZERO : mData.hashCode());
}

sbool PlaygroundLog::isNull() const {
   return(!mData);
}

String PlaygroundLog::toString() const {
   return(isNull() ? String::NULLSTR : "PlaygroundLog"_s);
}
} // namespace com::example::completeness
