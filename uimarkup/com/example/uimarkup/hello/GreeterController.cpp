// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: the Getting Started controller's state and its handler.
#include "com/example/uimarkup/hello/GreeterController.hpp"

namespace com::example::uimarkup::hello {
struct GreeterController::Data {
   SafePointer<Label>     dGreeting { null };
   SafePointer<TextField> dNameField { null };
};

GreeterController::GreeterController() : mData(SafePointer<Data>::create()) {
}

SafePointer<Label> GreeterController::greeting() const {
   return(mData->dGreeting);
}

void GreeterController::setGreeting(SafePointer<Label> greeting) {
   mData->dGreeting = greeting;
}

SafePointer<TextField> GreeterController::nameField() const {
   return(mData->dNameField);
}

void GreeterController::setNameField(SafePointer<TextField> nameField) {
   mData->dNameField = nameField;
}

void GreeterController::greet() {
   const String entered = mData->dNameField->text().trim();

   mData->dGreeting->setText(entered.isEmpty() ? "Hello!"_s : "Hello, "_s + entered + "!"_s);
}
} // namespace com::example::uimarkup::hello
