/*
 * JSON mapper guide sample class implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/json/mapper/Person.hpp"

#include "com/srishticpp/time/TimeZone.hpp"

namespace com::example::json::mapper {

using com::srishticpp::time::TimeZone;

struct Person::Data {
   String            dId;
   String            dFullName;
   sint              dAge { 0_si };
   PersonStatus      dStatus { PersonStatus::ACTIVE };
   Date              dDateOfBirth { Date::of(1970_si, 1_si, 1_si, TimeZone::utc()) };
   Date              dJoiningDate { Date::of(2024_si, 1_si, 1_si, 9_si, 0_si, 0_si, TimeZone::utc()) };
   String            dAccessCode;
   ArrayList<String> dTags;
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

Date Person::getDateOfBirth() const {
   return(mData->dDateOfBirth);
}

void Person::setDateOfBirth(Date value) {
   mData->dDateOfBirth = value;
}

Date Person::getJoiningDate() const {
   return(mData->dJoiningDate);
}

void Person::setJoiningDate(Date value) {
   mData->dJoiningDate = value;
}

String Person::getAccessCode() const {
   return(mData->dAccessCode);
}

void Person::setAccessCode(const String& value) {
   mData->dAccessCode = value;
}

ArrayList<String> Person::getTags() const {
   return(mData->dTags);
}

void Person::setTags(const ArrayList<String>& value) {
   mData->dTags = value;
}
} // namespace com::example::json::mapper
