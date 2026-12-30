// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Customer.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: One customer of the customer management example.
 */
#include "com/example/uimarkup/customers/Customer.hpp"

#include "com/srishticpp/lang/Objects.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::uimarkup::customers {
struct Customer::Data {
   Property<String> dName { String::EMPTY };
   Property<String> dEmail { String::EMPTY };
   Property<String> dCity { String::EMPTY };
   Property<sbool>  dActive { true };
};

Customer::Customer() : mData(SafePointer<Data>::create()) {
}

Customer::Customer(snull) : Object(null), DefaultObject(null), mData(null) {
}

Customer::Customer(const String& name, const String& email, const String& city, sbool active) :
   mData(SafePointer<Data>::create()) {
   mData->dName.set(name);
   mData->dEmail.set(email);
   mData->dCity.set(city);
   mData->dActive.set(active);
}

Property<String> Customer::nameProperty() const {
   return(mData->dName);
}

Property<String> Customer::emailProperty() const {
   return(mData->dEmail);
}

Property<String> Customer::cityProperty() const {
   return(mData->dCity);
}

Property<sbool> Customer::activeProperty() const {
   return(mData->dActive);
}

sbool Customer::equals(const Object& other) const {
   // One customer is one record: two handles are equal when they share it.
   const Customer *that = Objects::getEqualsPointer(this, other);

   return(that != null && that->mData.getPointer() == mData.getPointer());
}

HashCode Customer::hashCode() const {
   if (isNull()) {
      return(HashCode::ZERO);
   }
   return(HashCode(static_cast<sulong>(System::identityHashCode(*this))));
}

sbool Customer::isNull() const {
   return(!mData);
}

ObjectIdentity Customer::objectIdentity() const {
   return(ObjectIdentity::ofStorage(mData));
}

String Customer::toString() const {
   if (isNull()) {
      return("null"_s);
   }
   StringBuilder text;

   text.append(mData->dName.get()).append(" <"_s).append(mData->dEmail.get()).append(">"_s);
   return(text.toString());
}
} // namespace com::example::uimarkup::customers
