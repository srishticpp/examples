// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/response/MessageResponse.hpp"

namespace com::example::httpserver::minimal::response {

struct MessageResponse::Data {
   String dMessage;
};

MessageResponse::MessageResponse() : mData(SafePointer<Data>::create()) {
}

MessageResponse::MessageResponse(const String& message)
   : mData(SafePointer<Data>::create()) {
   mData->dMessage = message;
}

MessageResponse::MessageResponse(snull) : DefaultObject(null), mData(null) {
}

MessageResponse::~MessageResponse() = default;

String MessageResponse::getMessage() const {
   return(mData->dMessage);
}

void MessageResponse::setMessage(const String& value) {
   mData->dMessage = value;
}
}  // namespace com::example::httpserver::minimal::response
