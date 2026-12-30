/*
 * Reads the application features example's request body from JSON.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/CreateUserJsonAdapter.hpp"

#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::web {

CreateUserRequest CreateUserJsonAdapter::read(const JsonElement& element) const {
   return(CreateUserRequest(element.asObject().getString("name"_s)));
}
} // namespace com::example::web
