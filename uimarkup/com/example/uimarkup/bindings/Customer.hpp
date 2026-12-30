// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Customer.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The model the bindings playground's path steps through.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_BINDINGS_CUSTOMER_HPP
#define COM_EXAMPLE_UIMARKUP_BINDINGS_CUSTOMER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::uimarkup::bindings {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * A customer, the model a binding path steps through: `${customer.name}`. The application registers it with
 * `MarkupBindings::registerModel<Customer>()` and reflects its `nameProperty()`.
 */
class Customer : public DefaultObject {
public:
   /// A customer named `name`.
   explicit Customer(const String& name);

   /// The name, observable and writable: a two-way binding writes the field's text here.
   Property<String> nameProperty();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::bindings

#endif // COM_EXAMPLE_UIMARKUP_BINDINGS_CUSTOMER_HPP
