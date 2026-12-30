// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Contact.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: A row of the declarative playground's lists page.
 */

#include "com/example/ui/declarative/Contact.hpp"

namespace com::example::ui::declarative {
struct Contact::Data {
   Property<String> dName { String::EMPTY };
   String           dCity;
};

Contact::Contact() : Contact(String::EMPTY, String::EMPTY) {
}

Contact::Contact(snull) : Object(null), DefaultObject(null), mData(null) {
}

Contact::Contact(const String& name, const String& city) : mData(SafePointer<Data>::create()) {
   mData->dName.set(name);
   mData->dCity = city;
}

Property<String> Contact::nameProperty() const {
   return(mData->dName);
}

String Contact::city() const {
   return(mData->dCity);
}

void Contact::setCity(String value) {
   mData->dCity = value;
}

sbool Contact::isNull() const {
   return(!mData);
}

ObjectIdentity Contact::objectIdentity() const {
   return(ObjectIdentity::ofStorage(mData));
}

String Contact::toString() const {
   return(isNull() ? String::EMPTY : mData->dName.get());
}
} // namespace com::example::ui::declarative
