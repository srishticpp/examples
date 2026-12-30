/*
 * Request body the application features example binds, validates and echoes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/CreateUserRequest.hpp"

namespace com::example::web {

struct CreateUserRequest::Data {
   String dName;
};

CreateUserRequest::CreateUserRequest() : CreateUserRequest(String::EMPTY) {
}

CreateUserRequest::CreateUserRequest(const String& name) : mData(SafePointer<Data>::create()) {
   mData->dName = name;
}

String CreateUserRequest::getName() const {
   return(mData->dName);
}
} // namespace com::example::web
