/*
 * Writes the application features example's response entity as JSON.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/CreateUserJsonWriter.hpp"

#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/String.hpp"

using com::srishticpp::json::JsonObject;
using namespace com::srishticpp::lang;

namespace com::example::web {

JsonElement CreateUserJsonWriter::write(const CreateUserRequest& value) const {
   JsonObject object;

   object.put("name"_s, value.getName());
   return(JsonElement(object));
}
} // namespace com::example::web
