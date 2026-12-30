// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti auth: authenticate a user against PostgreSQL, trade the login for a
// bearer token, and run a permission-gated deployment over SSH.
//
// The pieces are the ones an application supplies to the auth module:
// UserAccountRepository reads users from the schema in schema.sql,
// PostgresPasswordAuthenticationProvider checks a password with
// Argon2PasswordEncoder, DigestBearerAuthenticationProvider accepts the token
// an external issuer handed out, and DeploymentController refuses anyone
// without the deployment.create permission. It needs a live database and SSH
// host (see README.md in this folder) and prints how to configure them when
// the environment is not set.
#include "com/example/auth/postgresdeployment/Argon2PasswordEncoder.hpp"
#include "com/example/auth/postgresdeployment/DeploymentController.hpp"
#include "com/example/auth/postgresdeployment/DeploymentService.hpp"
#include "com/example/auth/postgresdeployment/DigestBearerAuthenticationProvider.hpp"
#include "com/example/auth/postgresdeployment/PostgresPasswordAuthenticationProvider.hpp"
#include "com/example/auth/postgresdeployment/UserAccountRepository.hpp"

#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationContext.hpp"
#include "com/srishticpp/auth/AuthenticationProvider.hpp"
#include "com/srishticpp/auth/Authenticator.hpp"
#include "com/srishticpp/auth/AuthenticatorBuilder.hpp"
#include "com/srishticpp/auth/BearerTokenCredentials.hpp"
#include "com/srishticpp/auth/UsernamePasswordCredentials.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/SecretString.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sdbc/DataSource.hpp"
#include "com/srishticpp/sdbc/DriverManagerDataSource.hpp"
#include "com/srishticpp/sdbc/postgres/PostgresDriver.hpp"

using namespace com::srishticpp::auth;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::sdbc;
using namespace com::srishticpp::sdbc::postgres;

namespace com::example::auth::postgresdeployment {

/// Wires the deployment example together from the environment and runs one deployment.
class PostgresDeploymentDemo final {
public:
   static void main(sunused const Array<String>& args) {
      const String databaseUrl =
         System::getEnv("SRISHTI_POSTGRES_TEST_URL"_s);
      const String username =
         System::getEnv("SRISHTI_AUTH_USERNAME"_s);
      const String password =
         System::getEnv("SRISHTI_AUTH_PASSWORD"_s);
      const String accessToken =
         System::getEnv("SRISHTI_EXTERNAL_ACCESS_TOKEN"_s);
      const String sshHost =
         System::getEnv("SRISHTI_SSH_DEMO_HOST"_s);
      const String sshUser =
         System::getEnv("SRISHTI_SSH_DEMO_USER"_s);
      const String configuredCommand =
         System::getEnv("SRISHTI_SSH_DEMO_COMMAND"_s);

      if (databaseUrl.isNull() || username.isNull() || password.isNull() ||
          accessToken.isNull() || sshHost.isNull() || sshUser.isNull()) {
         System::out.println(
            "See examples/auth/com/example/auth/postgresdeployment/README.md for the "_s +
            "required database, login, bearer-token, and SSH settings."_s);
         return;
      }

      PostgresDriver::registerDriver();
      SafePointer<DataSource> dataSource =
         SafePointer<DriverManagerDataSource>::create(databaseUrl);
      SafePointer<UserAccountRepository> repository =
         SafePointer<UserAccountRepository>::create(dataSource);
      SafePointer<AuthenticationProvider> passwordProvider =
         SafePointer<PostgresPasswordAuthenticationProvider>::create(
            repository, SafePointer<Argon2PasswordEncoder>::create());
      Authenticator passwordAuthenticator = Authenticator::builder()
                                            .addProvider(passwordProvider)
                                            .build();
      UsernamePasswordCredentials login(
         username, SecretString::of(password));
      Authentication passwordAuthentication =
         passwordAuthenticator.authenticate(login);

      System::out.println(
         "Password accepted for "_s +
         passwordAuthentication.principal().name() +
         "; an external issuer now returns an access token."_s);

      SecretString issuedToken = SecretString::of(accessToken);
      SafePointer<AuthenticationProvider> bearerProvider =
         SafePointer<DigestBearerAuthenticationProvider>::create(
            issuedToken, passwordAuthentication);
      Authenticator bearerAuthenticator = Authenticator::builder()
                                          .addProvider(bearerProvider)
                                          .build();
      BearerTokenCredentials bearer(SecretString::of(accessToken));
      Authentication         requestAuthentication =
         bearerAuthenticator.authenticate(bearer);
      SafePointer<DeploymentController> controller =
         SafePointer<DeploymentController>::create(
            SafePointer<DeploymentService>::create());
      const String command = configuredCommand.isNull()
         ? "./deploy.sh"_s : configuredCommand;

      const String output = AuthenticationContext::runAs(
         requestAuthentication, [&]() {
            return(controller->deploy(sshHost, sshUser, command));
         });
      System::out.print(output);
   }
};
} // namespace com::example::auth::postgresdeployment

SRISHTI_MAIN(com::example::auth::postgresdeployment::PostgresDeploymentDemo)
