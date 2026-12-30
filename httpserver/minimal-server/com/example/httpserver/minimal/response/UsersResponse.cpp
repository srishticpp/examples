// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/response/UsersResponse.hpp"

namespace com::example::httpserver::minimal::response {

struct UsersResponse::Data {
   ArrayList<UserBean> dUsers;
};

UsersResponse::UsersResponse() : mData(SafePointer<Data>::create()) {
}

UsersResponse::UsersResponse(snull) : DefaultObject(null), mData(null) {
}

UsersResponse::~UsersResponse() = default;

ArrayList<UserBean> UsersResponse::getUsers() const {
   return(mData->dUsers);
}

void UsersResponse::setUsers(const ArrayList<UserBean>& value) {
   mData->dUsers = value;
}
}  // namespace com::example::httpserver::minimal::response
