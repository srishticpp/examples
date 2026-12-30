/*
 * Request body the application features example binds, validates and echoes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_CREATEUSERREQUEST_HPP
#define COM_EXAMPLE_WEB_CREATEUSERREQUEST_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief The body of POST /users: the name of the user to create.
 *
 * CreateUserJsonAdapter reads it from JSON, CreateUserValidator rejects a blank
 * name, and CreateUserJsonWriter writes it back. It is immutable, so copies
 * sharing one state is unobservable.
 */
class CreateUserRequest : public DefaultObject {
public:

   /**
    * @brief Creates a request with an empty name.
    */
   CreateUserRequest();

   /**
    * @brief Creates a request for the given name.
    *
    * @param name the user's name, as sent
    */
   explicit CreateUserRequest(const String& name);

   /**
    * @brief Returns the user's name, as sent.
    *
    * @return the name
    */
   String getName() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_CREATEUSERREQUEST_HPP
