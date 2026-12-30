/*
 * Response DTO wrapping one user in the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_USER_RESPONSE_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_USER_RESPONSE_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/example/httpserver/minimal/bean/UserBean.hpp"

namespace com::example::httpserver::minimal::response {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::example::httpserver::minimal::bean::UserBean;
/// @endcond

/**
 * @brief Response DTO wrapping a single user: {"user":{...}}.
 *
 * Serialized to the response body by JsonMapper through
 * UserResponse.reflect.cpp. Copies share one state. Not synchronized.
 *
 * @par Usage
 * @code
 * UserBean bean;
 * bean.setId(1_sl);
 * UserResponse response;
 * response.setUser(bean);
 * response.getUser().getId();   // 1
 * @endcode
 *
 * @since SCPP1.0
 */
class UserResponse : public DefaultObject {
public:

   /**
    * @brief Creates an empty UserResponse with every property at its default.
    *
    * @par Usage
    * @code
    * UserResponse response;
    * response.getUser().getId();   // 0: an empty user
    * @endcode
    */
   UserResponse();

   /**
    * @brief Creates a null-state UserResponse.
    *
    * @param nullToken the null token, snull
    */
   UserResponse(snull nullToken);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UserResponse() override;

   /**
    * @brief Returns the wrapped user.
    *
    * @return the wrapped user
    */
   UserBean getUser() const;

   /**
    * @brief Sets the wrapped user.
    *
    * @param value the new value
    */
   void setUser(const UserBean& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
}  // namespace com::example::httpserver::minimal::response

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_USER_RESPONSE_HPP
