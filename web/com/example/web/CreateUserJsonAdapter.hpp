/*
 * Reads the application features example's request body from JSON.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_CREATEUSERJSONADAPTER_HPP
#define COM_EXAMPLE_WEB_CREATEUSERJSONADAPTER_HPP

#include "com/example/web/CreateUserRequest.hpp"

#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/web/conversion/JsonBodyAdapter.hpp"

namespace com::example::web {

/// @cond INTERNAL
using com::srishticpp::json::JsonElement;
using com::srishticpp::web::conversion::JsonBodyAdapter;
/// @endcond

/**
 * @brief Reads a CreateUserRequest from a JSON object's "name" member.
 */
class CreateUserJsonAdapter final : public JsonBodyAdapter<CreateUserRequest> {
public:

   /**
    * @brief Builds the request from the element's "name" member.
    *
    * @param element the parsed request body
    * @return the bound request
    */
   CreateUserRequest read(const JsonElement& element) const override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_CREATEUSERJSONADAPTER_HPP
