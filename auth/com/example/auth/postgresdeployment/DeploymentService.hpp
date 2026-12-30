/*
 * Runs the deployment command on a host over SSH.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DEPLOYMENTSERVICE_HPP
#define COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DEPLOYMENTSERVICE_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::auth::postgresdeployment {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Runs a deployment command on a remote host over SSH, authenticating
 * with the local SSH agent.
 *
 * It does no authorization of its own; DeploymentController decides whether
 * the current caller may deploy. Stateless.
 */
class DeploymentService final : public DefaultObject {
public:

   /**
    * @brief Runs a command on a host and returns what it printed.
    *
    * @param host the SSH host
    * @param sshUsername the remote account
    * @param command the shell command to run
    * @return the command's standard output
    * @throws Throwable when the command exits unsuccessfully
    */
   String deploy(const String& host, const String& sshUsername, const String& command) const;
};
} // namespace com::example::auth::postgresdeployment

#endif // COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DEPLOYMENTSERVICE_HPP
