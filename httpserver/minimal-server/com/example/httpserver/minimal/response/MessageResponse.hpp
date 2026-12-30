/*
 * Message envelope DTO of the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_MESSAGE_RESPONSE_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_MESSAGE_RESPONSE_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::httpserver::minimal::response {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Simple message envelope DTO: {"message":"..."}.
 *
 * Serialized by JsonMapper through MessageResponse.reflect.cpp. Copies share
 * one state. Not synchronized.
 *
 * @par Usage
 * @code
 * MessageResponse response("user deleted"_s);
 * JsonMapper::toJson(response);    // {"message":"user deleted"}
 * @endcode
 *
 * @since SCPP1.0
 */
class MessageResponse : public DefaultObject {
public:

   /**
    * @brief Creates an empty MessageResponse with every property at its default.
    *
    * @par Usage
    * @code
    * MessageResponse response;
    * response.setMessage("saved"_s);
    * JsonMapper::toJson(response);   // {"message":"saved"}
    * @endcode
    */
   MessageResponse();

   /**
    * @brief Creates an envelope carrying a message; the JSON-creator form.
    *
    * @param message the message text
    *
    * @par Usage
    * @code
    * MessageResponse response("user deleted"_s);
    * response.getMessage();   // "user deleted"
    * @endcode
    */
   explicit MessageResponse(const String& message); // JSON-creator form (SR_CONSTRUCTOR)

   /**
    * @brief Creates a null-state MessageResponse.
    *
    * @param nullToken the null token, snull
    */
   MessageResponse(snull nullToken);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~MessageResponse() override;

   /**
    * @brief Returns the message text.
    *
    * @return the message text
    */
   String getMessage() const;

   /**
    * @brief Sets the message text.
    *
    * @param value the new value
    */
   void setMessage(const String& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
}  // namespace com::example::httpserver::minimal::response

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_MESSAGE_RESPONSE_HPP
