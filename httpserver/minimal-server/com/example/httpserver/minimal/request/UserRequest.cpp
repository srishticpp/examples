// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/request/UserRequest.hpp"

namespace com::example::httpserver::minimal::request {

struct UserRequest::Data {
   String dName;
   String dRole;
};

UserRequest::UserRequest() : mData(SafePointer<Data>::create()) {
}

UserRequest::UserRequest(snull) : DefaultObject(null), mData(null) {
}

UserRequest::~UserRequest() = default;

String UserRequest::getName() const {
   return(mData->dName);
}

void UserRequest::setName(const String& value) {
   mData->dName = value;
}

String UserRequest::getRole() const {
   return(mData->dRole);
}

void UserRequest::setRole(const String& value) {
   mData->dRole = value;
}
}  // namespace com::example::httpserver::minimal::request
