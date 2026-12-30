/*
 * Request DTO for creating or updating a user in the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_REQUEST_USER_REQUEST_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_REQUEST_USER_REQUEST_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::httpserver::minimal::request {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Request DTO for creating or updating a user: {"name","role"}.
 *
 * Deserialized from the request body by JsonMapper through
 * UserRequest.reflect.cpp. A property absent from the body stays empty, which
 * is how PATCH expresses a partial update. Copies share one state. Not
 * synchronized.
 *
 * @par Usage
 * @code
 * UserRequest request = JsonMapper::fromJson<UserRequest>("{\"name\":\"Ada\"}"_s);
 * request.getName();            // "Ada"
 * request.getRole().isEmpty();  // true: absent from the body
 * @endcode
 *
 * @since SCPP1.0
 */
class UserRequest : public DefaultObject {
public:

   /**
    * @brief Creates an empty UserRequest with every property at its default.
    *
    * @par Usage
    * @code
    * UserRequest request;
    * request.getName().isEmpty();   // true
    * @endcode
    */
   UserRequest();

   /**
    * @brief Creates a null-state UserRequest.
    *
    * @param nullToken the null token, snull
    */
   UserRequest(snull nullToken);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UserRequest() override;

   /**
    * @brief Returns the requested user name.
    *
    * @return the requested user name
    */
   String getName() const;

   /**
    * @brief Sets the requested user name.
    *
    * @param value the new value
    */
   void setName(const String& value);

   /**
    * @brief Returns the requested user role.
    *
    * @return the requested user role
    */
   String getRole() const;

   /**
    * @brief Sets the requested user role.
    *
    * @param value the new value
    */
   void setRole(const String& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
}  // namespace com::example::httpserver::minimal::request

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_REQUEST_USER_REQUEST_HPP
