/*
 * Permission-gated entry point to the deployment service.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DEPLOYMENTCONTROLLER_HPP
#define COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DEPLOYMENTCONTROLLER_HPP

#include "com/example/auth/postgresdeployment/DeploymentService.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::auth::postgresdeployment {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief The application's front door for deployments: requires the
 * `deployment.create` permission of whoever AuthenticationContext says is
 * calling, then delegates to DeploymentService.
 *
 * Copies share one service.
 */
class DeploymentController final : public DefaultObject {
public:

   /**
    * @brief Creates a controller over a service.
    *
    * @param service what performs the deployment
    */
   explicit DeploymentController(SafePointer<DeploymentService> service);

   /**
    * @brief Deploys on behalf of the current caller.
    *
    * @param host the SSH host
    * @param sshUsername the remote account
    * @param command the shell command to run
    * @return the command's standard output
    * @throws AuthorizationException when the caller lacks `deployment.create`
    */
   String deploy(const String& host, const String& sshUsername, const String& command) const;

   /// @brief Returns whether this controller has no service.
   sbool isNull() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::auth::postgresdeployment

#endif // COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DEPLOYMENTCONTROLLER_HPP
