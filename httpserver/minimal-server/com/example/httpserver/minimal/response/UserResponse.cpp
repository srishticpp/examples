// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/response/UserResponse.hpp"

namespace com::example::httpserver::minimal::response {

struct UserResponse::Data {
   UserBean dUser;
};

UserResponse::UserResponse() : mData(SafePointer<Data>::create()) {
}

UserResponse::UserResponse(snull) : DefaultObject(null), mData(null) {
}

UserResponse::~UserResponse() = default;

UserBean UserResponse::getUser() const {
   return(mData->dUser);
}

void UserResponse::setUser(const UserBean& value) {
   mData->dUser = value;
}
}  // namespace com::example::httpserver::minimal::response
