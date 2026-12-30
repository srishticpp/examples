// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Customer.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The model the bindings playground's path steps through.
 */
#include "com/example/uimarkup/bindings/Customer.hpp"

namespace com::example::uimarkup::bindings {
struct Customer::Data {
   Property<String> dName;

   explicit Data(const String& name) : dName(name) {
   }
};

Customer::Customer(const String& name) : mData(SafePointer<Data>::create(name)) {
}

Property<String> Customer::nameProperty() {
   return(mData->dName);
}
} // namespace com::example::uimarkup::bindings
