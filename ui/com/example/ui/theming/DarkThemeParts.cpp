// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// DarkThemeParts: the shared handles of the theming example's window and status line.
#include "com/example/ui/theming/DarkThemeParts.hpp"

namespace com::example::ui::theming {

struct DarkThemeParts::Data {
   SafePointer<SrishtiWindow> dShell;
   SafePointer<Label>         dSaid;
};

DarkThemeParts::DarkThemeParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

DarkThemeParts::DarkThemeParts(snull) : DefaultObject(null), mData(null) {
}

DarkThemeParts::~DarkThemeParts() = default;

sbool DarkThemeParts::isNull() const {
   return(!mData);
}

SafePointer<SrishtiWindow> DarkThemeParts::getShell() const {
   return(mData->dShell);
}

void DarkThemeParts::setShell(SafePointer<SrishtiWindow> value) {
   mData->dShell = value;
}

SafePointer<Label> DarkThemeParts::getSaid() const {
   return(mData->dSaid);
}

void DarkThemeParts::setSaid(SafePointer<Label> value) {
   mData->dSaid = value;
}
} // namespace com::example::ui::theming
