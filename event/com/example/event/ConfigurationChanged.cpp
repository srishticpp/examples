/*
 * Event ListenerPriorityDemo delivers to listeners in priority order.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/event/ConfigurationChanged.hpp"

namespace com::example::event {

struct ConfigurationChanged::Data {
   String dKey;
};

ConfigurationChanged::ConfigurationChanged(String key)
   : mData(SafePointer<Data>::create()) {
   mData->dKey = key;
}

ConfigurationChanged::~ConfigurationChanged() = default;

String ConfigurationChanged::getKey() const {
   return(mData->dKey);
}
} // namespace com::example::event
