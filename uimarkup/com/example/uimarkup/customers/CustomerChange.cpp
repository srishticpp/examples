// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomerChange.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: One undoable change to the customer directory.
 */
#include "com/example/uimarkup/customers/CustomerChange.hpp"

#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"

namespace com::example::uimarkup::customers {
using com::srishticpp::ui::UiStrings;

struct CustomerChange::Data {
   String            dKey;
   String            dName;
   Function<sbool()> dApply;
   Function<sbool()> dRevert;
};

CustomerChange::CustomerChange(const String& key, const String& name, Function<sbool()> apply,
                               Function<sbool()> revert) :
   mData(SafePointer<Data>::create()) {
   mData->dKey    = key;
   mData->dName   = name;
   mData->dApply  = apply;
   mData->dRevert = revert;
}

sbool CustomerChange::redo() {
   return(mData->dApply.apply());
}

sbool CustomerChange::undo() {
   return(mData->dRevert.apply());
}

String CustomerChange::text() const {
   return(UiStrings::of(mData->dKey, mData->dName));
}

sbool CustomerChange::equals(const Object& other) const {
   return(this == &other);
}

HashCode CustomerChange::hashCode() const {
   if (isNull()) {
      return(HashCode::ZERO);
   }
   return(HashCode(static_cast<sulong>(System::identityHashCode(*this))));
}

sbool CustomerChange::isNull() const {
   return(!mData);
}

String CustomerChange::toString() const {
   return(isNull() ? "null"_s : text());
}
} // namespace com::example::uimarkup::customers
