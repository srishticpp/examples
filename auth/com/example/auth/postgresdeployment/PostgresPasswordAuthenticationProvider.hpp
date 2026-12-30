/*
 * Username/password authentication against the deployment example database.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_POSTGRESPASSWORDAUTHENTICATIONPROVIDER_HPP
#define COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_POSTGRESPASSWORDAUTHENTICATIONPROVIDER_HPP

#include "com/example/auth/postgresdeployment/UserAccountRepository.hpp"
#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationProvider.hpp"
#include "com/srishticpp/auth/Credentials.hpp"
#include "com/srishticpp/auth/PasswordEncoder.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::auth::postgresdeployment {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::auth::Authentication;
using com::srishticpp::auth::AuthenticationProvider;
using com::srishticpp::auth::Credentials;
using com::srishticpp::auth::PasswordEncoder;
/// @endcond

/**
 * @brief Authenticates username/password credentials against accounts read by a
 * UserAccountRepository, checking account status before the password.
 *
 * An unknown user and a wrong password fail with the same message, so a caller
 * cannot probe which usernames exist. Copies share the repository and encoder.
 */
class PostgresPasswordAuthenticationProvider final : public DefaultObject, public AuthenticationProvider {
public:

   /**
    * @brief Creates a provider.
    *
    * @param repository where accounts are read from
    * @param passwordEncoder how stored hashes are checked
    */
   PostgresPasswordAuthenticationProvider(SafePointer<UserAccountRepository> repository,
                                          SafePointer<PasswordEncoder> passwordEncoder);

   /// @brief Returns whether the credentials are a username and password.
   sbool supports(const Credentials& credentials) const noexcept override;

   /**
    * @brief Authenticates a username and password.
    *
    * @param credentials the username/password credentials
    * @return the authenticated user with the roles and permissions of the account
    * @throws BadCredentialsException when the user is unknown or the password is wrong
    */
   Authentication authenticate(const Credentials& credentials) const override;

   /// @brief Returns "postgres-password".
   String name() const override;

   /// @brief Returns whether this provider has no state.
   sbool isNull() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::auth::postgresdeployment

#endif // COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_POSTGRESPASSWORDAUTHENTICATIONPROVIDER_HPP
