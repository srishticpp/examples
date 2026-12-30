// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// PopoverParts: the shared handles of the popover example's controls.
#include "com/example/ui/dialogs/PopoverParts.hpp"

namespace com::example::ui::dialogs {

struct PopoverParts::Data {
   SafePointer<Popover>      dFilter;
   SafePointer<NumericField> dSince;
   SafePointer<Switch>       dFailed;
   SafePointer<SearchField>  dNamed;
   SafePointer<Label>        dSummary;
};

PopoverParts::PopoverParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

PopoverParts::PopoverParts(snull) : DefaultObject(null), mData(null) {
}

PopoverParts::~PopoverParts() = default;

sbool PopoverParts::isNull() const {
   return(!mData);
}

SafePointer<Popover> PopoverParts::getFilter() const {
   return(mData->dFilter);
}

void PopoverParts::setFilter(SafePointer<Popover> value) {
   mData->dFilter = value;
}

SafePointer<NumericField> PopoverParts::getSince() const {
   return(mData->dSince);
}

void PopoverParts::setSince(SafePointer<NumericField> value) {
   mData->dSince = value;
}

SafePointer<Switch> PopoverParts::getFailed() const {
   return(mData->dFailed);
}

void PopoverParts::setFailed(SafePointer<Switch> value) {
   mData->dFailed = value;
}

SafePointer<SearchField> PopoverParts::getNamed() const {
   return(mData->dNamed);
}

void PopoverParts::setNamed(SafePointer<SearchField> value) {
   mData->dNamed = value;
}

SafePointer<Label> PopoverParts::getSummary() const {
   return(mData->dSummary);
}

void PopoverParts::setSummary(SafePointer<Label> value) {
   mData->dSummary = value;
}
} // namespace com::example::ui::dialogs
