/*
 * Username/password authentication against the deployment example database.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/auth/postgresdeployment/PostgresPasswordAuthenticationProvider.hpp"
#include "com/srishticpp/auth/AccountStatusChecker.hpp"
#include "com/srishticpp/auth/AuthenticationMethod.hpp"
#include "com/srishticpp/auth/BadCredentialsException.hpp"
#include "com/srishticpp/auth/CredentialType.hpp"
#include "com/srishticpp/auth/Principal.hpp"
#include "com/srishticpp/auth/UsernamePasswordCredentials.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/NativeObjects.hpp"

namespace com::example::auth::postgresdeployment {

using namespace com::srishticpp::auth;

struct PostgresPasswordAuthenticationProvider::Data {
   Data(SafePointer<UserAccountRepository> repository, SafePointer<PasswordEncoder> passwordEncoder)
      : dRepository(NativeObjects::move(repository)),
      dPasswordEncoder(NativeObjects::move(passwordEncoder)) {
   }

   SafePointer<UserAccountRepository> dRepository;
   SafePointer<PasswordEncoder>       dPasswordEncoder;
};

PostgresPasswordAuthenticationProvider::PostgresPasswordAuthenticationProvider(
   SafePointer<UserAccountRepository> repository,
   SafePointer<PasswordEncoder> passwordEncoder)
   : mData(SafePointer<Data>::create(NativeObjects::move(repository), NativeObjects::move(passwordEncoder))) {
}

sbool PostgresPasswordAuthenticationProvider::supports(const Credentials& credentials) const noexcept {
   return(credentials.credentialType() == CredentialType::USERNAME_PASSWORD);
}

Authentication PostgresPasswordAuthenticationProvider::authenticate(const Credentials& credentials) const {
   if (!supports(credentials)) {
      throw BadCredentialsException("Invalid username or password"_s);
   }
   const UsernamePasswordCredentials& login   = Class::cast<UsernamePasswordCredentials>(credentials);
   SafePointer<UserAccount>           account = mData->dRepository->findByUsername(login.username());

   if (account.isNull()) {
      throw BadCredentialsException("Invalid username or password"_s);
   }
   AccountStatusChecker().check(account->status());
   if (!mData->dPasswordEncoder->matches(login.password(), account->passwordHash())) {
      throw BadCredentialsException("Invalid username or password"_s);
   }
   return(Authentication::authenticated(
             Principal::user(account->id(), account->username()),
             account->roles(), account->permissions(),
             AuthenticationMethod::password()));
}

String PostgresPasswordAuthenticationProvider::name() const {
   return("postgres-password"_s);
}

sbool PostgresPasswordAuthenticationProvider::isNull() const {
   return(!mData);
}
} // namespace com::example::auth::postgresdeployment
