/*
 * Permission-gated entry point to the deployment service.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/auth/postgresdeployment/DeploymentController.hpp"
#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationContext.hpp"
#include "com/srishticpp/auth/AuthorizationManager.hpp"
#include "com/srishticpp/auth/Permission.hpp"
#include "com/srishticpp/lang/NativeObjects.hpp"

namespace com::example::auth::postgresdeployment {

using namespace com::srishticpp::auth;

struct DeploymentController::Data {
   explicit Data(SafePointer<DeploymentService> service)
      : dService(NativeObjects::move(service)) {
   }

   SafePointer<DeploymentService> dService;
};

DeploymentController::DeploymentController(SafePointer<DeploymentService> service)
   : mData(SafePointer<Data>::create(NativeObjects::move(service))) {
}

String DeploymentController::deploy(const String& host, const String& sshUsername, const String& command) const {
   const Authentication& current = AuthenticationContext::current();

   AuthorizationManager().requirePermission(current, Permission("deployment.create"_s));
   return(mData->dService->deploy(host, sshUsername, command));
}

sbool DeploymentController::isNull() const {
   return(!mData);
}
} // namespace com::example::auth::postgresdeployment
