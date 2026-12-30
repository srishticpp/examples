/*
 * Writes the application features example's response entity as JSON.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_CREATEUSERJSONWRITER_HPP
#define COM_EXAMPLE_WEB_CREATEUSERJSONWRITER_HPP

#include "com/example/web/CreateUserRequest.hpp"

#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/web/conversion/JsonBodyWriterAdapter.hpp"

namespace com::example::web {

/// @cond INTERNAL
using com::srishticpp::json::JsonElement;
using com::srishticpp::web::conversion::JsonBodyWriterAdapter;
/// @endcond

/**
 * @brief Writes a CreateUserRequest as the JSON object {"name": ...}.
 */
class CreateUserJsonWriter final : public JsonBodyWriterAdapter<CreateUserRequest> {
public:

   /**
    * @brief Builds the JSON object for the request.
    *
    * @param value the request to write
    * @return an object holding its name
    */
   JsonElement write(const CreateUserRequest& value) const override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_CREATEUSERJSONWRITER_HPP
