/*
 * Response DTO wrapping a list of users in the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_USERS_RESPONSE_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_USERS_RESPONSE_HPP

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/example/httpserver/minimal/bean/UserBean.hpp"

namespace com::example::httpserver::minimal::response {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::collection::ArrayList;
using com::example::httpserver::minimal::bean::UserBean;
/// @endcond

/**
 * @brief Response DTO wrapping a list of users: {"users":[...]}.
 *
 * Used by the list endpoint and serialized by JsonMapper through
 * UsersResponse.reflect.cpp. Copies share one state. Not synchronized.
 *
 * @par Usage
 * @code
 * ArrayList<UserBean> users;
 * users.add(UserBean());
 * UsersResponse response;
 * response.setUsers(users);
 * response.getUsers().size();   // 1
 * @endcode
 *
 * @since SCPP1.0
 */
class UsersResponse : public DefaultObject {
public:

   /**
    * @brief Creates an empty UsersResponse with every property at its default.
    *
    * @par Usage
    * @code
    * UsersResponse response;
    * response.getUsers().size();   // 0
    * @endcode
    */
   UsersResponse();

   /**
    * @brief Creates a null-state UsersResponse.
    *
    * @param nullToken the null token, snull
    */
   UsersResponse(snull nullToken);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UsersResponse() override;

   /**
    * @brief Returns the wrapped users.
    *
    * @return the wrapped users
    */
   ArrayList<UserBean> getUsers() const;

   /**
    * @brief Sets the wrapped users.
    *
    * @param value the new value
    */
   void setUsers(const ArrayList<UserBean>& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
}  // namespace com::example::httpserver::minimal::response

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSE_USERS_RESPONSE_HPP
