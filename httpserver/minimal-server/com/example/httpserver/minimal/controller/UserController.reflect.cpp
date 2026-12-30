/*
 * Reflection registration mapping the controller methods to REST routes.
 * It also makes the controller constructible by the ApplicationContext.
 * It registers when the program loads; nothing includes it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/http/server/controller/ControllerAnnotations.hpp"
#include "com/example/httpserver/minimal/controller/UserController.hpp"

using com::example::httpserver::minimal::controller::UserController;

SR_CLASS(UserController,
   SR_CLASS_ANNOTATIONS(
      SA_RestController(),
      SA_RequestMapping("/api/users")
   ),
   SR_METHOD(list,
      SA_GetMapping("")
   ),
   SR_METHOD(find,
      SA_GetMapping("/{id}"),
      SA_PathVariable(0, "id")
   ),
   SR_METHOD(create,
      SA_PostMapping(""),
      SA_RequestBody(0),
      SA_ResponseStatus(201)
   ),
   SR_METHOD(update,
      SA_PatchMapping("/{id}"),
      SA_PathVariable(0, "id"),
      SA_RequestBody(1)
   ),
   SR_METHOD(remove,
      SA_DeleteMapping("/{id}"),
      SA_PathVariable(0, "id")
   ),
   // No-arg bean: UserService is resolved through the service locator at
   // request time, not injected at construction.
   SR_CONSTRUCTOR());
