// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/response/ErrorResponse.hpp"

namespace com::example::httpserver::minimal::response {

struct ErrorResponse::Data {
   String dError;
};

ErrorResponse::ErrorResponse() : mData(SafePointer<Data>::create()) {
}

ErrorResponse::ErrorResponse(const String& error)
   : mData(SafePointer<Data>::create()) {
   mData->dError = error;
}

ErrorResponse::ErrorResponse(snull) : DefaultObject(null), mData(null) {
}

ErrorResponse::~ErrorResponse() = default;

String ErrorResponse::getError() const {
   return(mData->dError);
}

void ErrorResponse::setError(const String& value) {
   mData->dError = value;
}
}  // namespace com::example::httpserver::minimal::response
