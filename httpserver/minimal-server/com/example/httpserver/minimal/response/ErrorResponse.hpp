/*
 * Error envelope DTO of the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_ERROR_RESPONSE_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_ERROR_RESPONSE_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::httpserver::minimal::response {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Error envelope DTO: {"error":"...message..."}.
 *
 * Serialized by JsonMapper through ErrorResponse.reflect.cpp. Copies share one
 * state. Not synchronized.
 *
 * @par Usage
 * @code
 * ErrorResponse error("demo error"_s);
 * JsonMapper::toJson(error);    // {"error":"demo error"}
 * @endcode
 *
 * @since SCPP1.0
 */
class ErrorResponse : public DefaultObject {
public:

   /**
    * @brief Creates an empty ErrorResponse with every property at its default.
    *
    * @par Usage
    * @code
    * ErrorResponse error;
    * error.setError("demo error"_s);
    * JsonMapper::toJson(error);   // {"error":"demo error"}
    * @endcode
    */
   ErrorResponse();

   /**
    * @brief Creates an envelope carrying an error message; the JSON-creator form.
    *
    * @param error the error message
    *
    * @par Usage
    * @code
    * ErrorResponse error("not found"_s);
    * error.getError();   // "not found"
    * @endcode
    */
   explicit ErrorResponse(const String& error); // JSON-creator form (SR_CONSTRUCTOR)

   /**
    * @brief Creates a null-state ErrorResponse.
    *
    * @param nullToken the null token, snull
    */
   ErrorResponse(snull nullToken);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~ErrorResponse() override;

   /**
    * @brief Returns the error message.
    *
    * @return the error message
    */
   String getError() const;

   /**
    * @brief Sets the error message.
    *
    * @param value the new value
    */
   void setError(const String& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
}  // namespace com::example::httpserver::minimal::response

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_ERROR_RESPONSE_HPP
