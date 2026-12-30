// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Customer.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: One customer of the customer management example: the record its rows and its form bind to.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMER_HPP
#define COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::uimarkup::customers {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * One customer. Every field is an observable property, so a row's cell template that binds `${item.name}` shows a
 * change the moment it is made. A `Customer` is a handle: copies share one record, and `equals()` is that identity, so
 * the directory finds a customer by the record rather than by what it holds. A null-state customer is made by
 * `Customer(null)`.
 */
class Customer : public DefaultObject {
public:
   /// A customer with every field empty, and active.
   Customer();

   /// The null-state customer.
   explicit Customer(snull);

   /// A customer with these fields.
   Customer(const String& name, const String& email, const String& city, sbool active);

   /// The customer's name; required.
   Property<String> nameProperty() const;

   /// The customer's email address; required, and judged by the form's validator.
   Property<String> emailProperty() const;

   /// The city the customer is in; may be empty.
   Property<String> cityProperty() const;

   /// Whether the customer is active: the status column shows it.
   Property<sbool> activeProperty() const;

   sbool equals(const Object& other) const override;

   HashCode hashCode() const override;

   sbool isNull() const override;

   ObjectIdentity objectIdentity() const override;

   String toString() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::customers

#endif // COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMER_HPP
