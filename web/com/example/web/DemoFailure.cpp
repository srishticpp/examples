/*
 * Exception the application features example maps to a problem response.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/DemoFailure.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::web {

DemoFailure::DemoFailure() : WebException("demo failure"_s) {
}
} // namespace com::example::web
