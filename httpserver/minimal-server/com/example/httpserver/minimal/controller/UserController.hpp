/*
 * Declarative REST controller over UserService in the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_CONTROLLER_USER_CONTROLLER_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_CONTROLLER_USER_CONTROLLER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/example/httpserver/minimal/request/UserRequest.hpp"
#include "com/example/httpserver/minimal/response/MessageResponse.hpp"
#include "com/example/httpserver/minimal/response/UserResponse.hpp"
#include "com/example/httpserver/minimal/response/UsersResponse.hpp"

namespace com::example::httpserver::minimal::controller {
/// @cond INTERNAL
using com::example::httpserver::minimal::request::UserRequest;
using namespace ::com::srishticpp::lang;
using namespace com::example::httpserver::minimal::response;
/// @endcond

/**
 * @brief The declarative REST layer over UserService.
 *
 * One annotated class replaces the five explicit user handlers. Each mapped
 * method becomes an ordinary HttpHandler route (see UserController.reflect.cpp
 * for the mappings); parameter binding, JSON (de)serialization and
 * error-status mapping are generated at compile time by the controller layer.
 * The other routes (home, hello, echo, error) stay explicit handlers --
 * handlers remain the low-level, universal API, and controllers are optional
 * sugar for CRUD-style REST resources.
 *
 * The controller carries no injected state: each method resolves UserService
 * through the service locator, against the context MinimalServer installs as
 * the process-wide default, so it is safe to call from any request thread.
 *
 * @par Usage
 * @code
 * ApplicationContextBuilder beans;
 * DatabaseSetup::configure(beans);
 * beans.registerSingleton<UserController>();
 * ApplicationContext context = beans.build();
 * context.installAsDefault();
 * context.get<UserController>().find(1_sl).getUser().getId();   // 1 once seeded
 * @endcode
 *
 * @since SCPP1.0
 */
class UserController final : public DefaultObject {
public:

   /**
    * @brief Creates the controller; a no-arg bean registered with the context.
    *
    * It holds no injected dependencies: each method resolves UserService
    * through UserService::getInstance(). Resolution is deliberately lazy -- this
    * bean is created eagerly at build(), before installAsDefault() runs, so the
    * constructor must not touch the locator.
    */
   UserController() = default;

   /**
    * @brief GET /api/users: lists every user, ordered by id.
    *
    * @return the users, answered as 200 {"users":[...]}
    */
   UsersResponse list() const;

   /**
    * @brief GET /api/users/{id}: finds one user.
    *
    * @param id the user id from the path
    * @return the user, answered as 200 {"user":{...}}
    * @throws HttpStatusException 404 when no user has this id
    *
    * @par Usage
    * @code
    * UserController controller;
    * controller.find(1_sl).getUser().getName();   // "Maya" once the demo users are seeded
    * controller.find(99_sl);                      // throws HttpStatusException (404)
    * @endcode
    */
   UserResponse find(slong id) const;

   /**
    * @brief POST /api/users: creates a user.
    *
    * @param request the body; name and role are both required
    * @return the created user with its generated id, answered as 201 {"user":{...}}
    * @throws HttpStatusException 400 when name or role is empty
    *
    * @par Usage
    * @code
    * UserRequest request;
    * request.setName("Linus"_s);
    * request.setRole("viewer"_s);
    * controller.create(request).getUser().getId();   // the generated id, 4 after seeding
    * @endcode
    */
   UserResponse create(UserRequest request) const;

   /**
    * @brief PATCH /api/users/{id}: partially updates a user.
    *
    * An empty field in the body keeps the stored value.
    *
    * @param id the user id from the path
    * @param request the fields to change
    * @return the updated user, answered as 200 {"user":{...}}
    * @throws HttpStatusException 404 when no user has this id
    *
    * @par Usage
    * @code
    * UserRequest request;
    * request.setRole("admin"_s);
    * controller.update(2_sl, request).getUser().getRole();   // "admin"; the name is kept
    * @endcode
    */
   UserResponse update(slong id, UserRequest request) const;

   /**
    * @brief DELETE /api/users/{id}: removes a user.
    *
    * @param id the user id from the path
    * @return the message "user deleted", answered as 200 {"message":"user deleted"}
    * @throws HttpStatusException 404 when no user has this id
    *
    * @par Usage
    * @code
    * controller.remove(3_sl).getMessage();   // "user deleted"
    * controller.remove(3_sl);                // throws HttpStatusException (404)
    * @endcode
    */
   MessageResponse remove(slong id) const;
};
}  // namespace com::example::httpserver::minimal::controller

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_CONTROLLER_USER_CONTROLLER_HPP
