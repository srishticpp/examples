/*
 * Event AsyncPublishDemo publishes on a caller-owned executor.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/event/ReportRequested.hpp"

namespace com::example::event {

struct ReportRequested::Data {
   String dName;
};

ReportRequested::ReportRequested(String name)
   : mData(SafePointer<Data>::create()) {
   mData->dName = name;
}

ReportRequested::~ReportRequested() = default;

String ReportRequested::getName() const {
   return(mData->dName);
}
} // namespace com::example::event
