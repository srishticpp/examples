// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// ControlsParts: the shared handles of ControlsDemo's report line and progress controls.
#include "com/example/ui/controls/ControlsParts.hpp"

namespace com::example::ui::controls {

struct ControlsParts::Data {
   SafePointer<Label>       dSaid;
   SafePointer<ProgressBar> dProgress;
   SafePointer<Spinner>     dSpinner;
};

ControlsParts::ControlsParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

ControlsParts::ControlsParts(snull) : DefaultObject(null), mData(null) {
}

ControlsParts::~ControlsParts() = default;

sbool ControlsParts::isNull() const {
   return(!mData);
}

SafePointer<Label> ControlsParts::getSaid() const {
   return(mData->dSaid);
}

void ControlsParts::setSaid(SafePointer<Label> value) {
   mData->dSaid = value;
}

SafePointer<ProgressBar> ControlsParts::getProgress() const {
   return(mData->dProgress);
}

void ControlsParts::setProgress(SafePointer<ProgressBar> value) {
   mData->dProgress = value;
}

SafePointer<Spinner> ControlsParts::getSpinner() const {
   return(mData->dSpinner);
}

void ControlsParts::setSpinner(SafePointer<Spinner> value) {
   mData->dSpinner = value;
}
} // namespace com::example::ui::controls
