/*
 * Runs the deployment command on a host over SSH.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/auth/postgresdeployment/DeploymentService.hpp"
#include "com/srishticpp/ssh/SshCommandResult.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/client/SshClient.hpp"
#include "com/srishticpp/ssh/client/SshSession.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

namespace com::example::auth::postgresdeployment {

using com::srishticpp::ssh::SshCommandResult;
using com::srishticpp::ssh::SshHostKeyPolicy;
using com::srishticpp::ssh::client::SshClient;
using com::srishticpp::ssh::client::SshSession;

String DeploymentService::deploy(const String& host, const String& sshUsername, const String& command) const {
   // ACCEPT_NEW trusts a host the first time it is seen and refuses a changed key afterwards.
   const SshClient client = SshClient::newBuilder()
                            .host(host)
                            .username(sshUsername)
                            .sshAgent()
                            .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                            .build();
   SshSession             session = client.connect();
   const SshCommandResult result  = session.execute(command);

   session.close();
   if (!result.isSuccess()) {
      throw Throwable("Deployment command failed"_s);
   }
   return(result.standardOutputText());
}
} // namespace com::example::auth::postgresdeployment
