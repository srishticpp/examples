/*
 * Reflection guide sample class implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Person.hpp"

namespace com::example::lang::reflection {

struct Person::Data {
   String        dId;
   String        dFullName;
   sint          dAge { 0 };
   PersonStatus  dStatus { PersonStatus::ACTIVE };
   Array<String> dAliases;
};

Person::Person()
   : mData(SafePointer<Data>::create()) {
}

Person::Person(String id, String fullName, sint age)
   : mData(SafePointer<Data>::create()) {
   mData->dId       = id;
   mData->dFullName = fullName;
   mData->dAge      = age;
}

Person::~Person() = default;

String Person::getId() const {
   return(mData->dId);
}

void Person::setId(const String& value) {
   mData->dId = value;
}

Array<String> Person::getAliases() const {
   return(mData->dAliases);
}

void Person::setAliases(const Array<String>& value) {
   mData->dAliases = value;
}

String Person::getFullName() const {
   return(mData->dFullName);
}

void Person::setFullName(const String& value) {
   mData->dFullName = value;
}

sint Person::getAge() const {
   return(mData->dAge);
}

void Person::setAge(sint value) {
   mData->dAge = value;
}

PersonStatus Person::getStatus() const {
   return(mData->dStatus);
}

void Person::setStatus(PersonStatus value) {
   mData->dStatus = value;
}

String Person::describe() const {
   return(String::format("{} (#{})"_s, mData->dFullName, mData->dId));
}

void Person::addYears(sint years) {
   mData->dAge += years;
}
} // namespace com::example::lang::reflection
