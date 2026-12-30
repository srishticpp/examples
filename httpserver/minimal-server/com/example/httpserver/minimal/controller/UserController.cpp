// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/controller/UserController.hpp"

#include "com/srishticpp/http/server/controller/HttpStatusException.hpp"

#include "com/srishticpp/collection/ArrayList.hpp"

#include "com/example/httpserver/minimal/bean/UserBean.hpp"
#include "com/example/httpserver/minimal/entity/UserEntity.hpp"
#include "com/example/httpserver/minimal/service/UserService.hpp"

namespace com::example::httpserver::minimal::controller {

using com::srishticpp::collection::ArrayList;
using com::srishticpp::http::server::controller::HttpStatusException;
using com::example::httpserver::minimal::bean::UserBean;
using com::example::httpserver::minimal::entity::UserEntity;
using com::example::httpserver::minimal::service::UserService;

// Each method resolves the service through the locator at request time (the
// returned value handle shares state with the container singleton). Requests
// only arrive after MinimalServer has installed the default context, so the
// lazy lookup never races the eager bean creation at build().

UsersResponse UserController::list() const {
   const UserService           users    = UserService::getInstance();
   const ArrayList<UserEntity> entities = users.findAll();
   ArrayList<UserBean>         beans;

   for (sint i = 0_si; i < entities.size(); ++i) {
      beans.add(UserBean::populateBean(entities.get(i)));
   }

   UsersResponse body;

   body.setUsers(beans);
   return(body);
}

UserResponse UserController::find(slong id) const {
   const UserEntity entity = UserService::getInstance().findById(id);

   if (entity.isNull()) {
      throw HttpStatusException::notFound("user not found"_s);
   }

   UserResponse body;

   body.setUser(UserBean::populateBean(entity));
   return(body);
}

UserResponse UserController::create(UserRequest request) const {
   if (request.getName().isEmpty() || request.getRole().isEmpty()) {
      throw HttpStatusException::badRequest("name and role are required"_s);
   }

   UserBean user;

   user.setName(request.getName());
   user.setRole(request.getRole());

   UserResponse body;

   body.setUser(UserBean::populateBean(UserService::getInstance().insert(user.getEntity())));
   return(body);
}

UserResponse UserController::update(slong id, UserRequest request) const {
   // One resolution reused for both calls: findById and update share the handle.
   const UserService users  = UserService::getInstance();
   const UserEntity  entity = users.findById(id);

   if (entity.isNull()) {
      throw HttpStatusException::notFound("user not found"_s);
   }

   // Partial update: empty request fields keep the stored values.
   UserBean user = UserBean::populateBean(entity);

   if (!request.getName().isEmpty()) {
      user.setName(request.getName());
   }
   if (!request.getRole().isEmpty()) {
      user.setRole(request.getRole());
   }

   UserResponse body;

   body.setUser(UserBean::populateBean(users.update(user.getEntity())));
   return(body);
}

MessageResponse UserController::remove(slong id) const {
   if (!UserService::getInstance().remove(id)) {
      throw HttpStatusException::notFound("user not found"_s);
   }

   MessageResponse body;

   body.setMessage("user deleted"_s);
   return(body);
}
}  // namespace com::example::httpserver::minimal::controller
