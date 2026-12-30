/*
 * Typed controller the application features example routes to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_USERCONTROLLER_HPP
#define COM_EXAMPLE_WEB_USERCONTROLLER_HPP

#include "com/example/web/CreateUserRequest.hpp"

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/WebResponse.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::WebResponse;
/// @endcond

/**
 * @brief Serves GET /users/{userId} and POST /users through typed handler methods.
 *
 * find() reads typed path and query parameters through a BindingContext; create()
 * receives a body already bound and validated, and answers it through a
 * ResponseEntityConverter that writes JSON. Copies share one state; it never
 * changes after construction.
 */
class UserController final {
public:

   /**
    * @brief Creates the controller with its JSON response writer.
    */
   UserController();

   /**
    * @brief Answers {"id": <userId>, "view": <view>}, with view defaulting to "summary".
    *
    * @param request the request carrying {userId} and an optional ?view=
    * @return a JSON response
    */
   WebResponse find(WebRequest request) const;

   /**
    * @brief Answers 201 with the created user written back as JSON.
    *
    * @param input the bound and validated body
    * @param request the request, used to negotiate the response's media type
    * @return the 201 response
    */
   WebResponse create(const CreateUserRequest& input, WebRequest request) const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_USERCONTROLLER_HPP
