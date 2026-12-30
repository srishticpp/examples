/*
 * Event ErrorHandlingDemo publishes to one broken and two working listeners.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/event/UserRegistered.hpp"

namespace com::example::event {

struct UserRegistered::Data {
   String dEmail;
};

UserRegistered::UserRegistered(String email)
   : mData(SafePointer<Data>::create()) {
   mData->dEmail = email;
}

UserRegistered::~UserRegistered() = default;

String UserRegistered::getEmail() const {
   return(mData->dEmail);
}
} // namespace com::example::event
