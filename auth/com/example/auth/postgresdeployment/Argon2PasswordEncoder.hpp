/*
 * PasswordEncoder backed by the crypto module Argon2id hash.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_ARGON2PASSWORDENCODER_HPP
#define COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_ARGON2PASSWORDENCODER_HPP

#include "com/srishticpp/auth/PasswordEncoder.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SecretString.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::auth::postgresdeployment {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::auth::PasswordEncoder;
/// @endcond

/**
 * @brief A PasswordEncoder over crypto::PasswordHash (Argon2id).
 *
 * Stateless, so every instance is interchangeable and thread-safe. The raw
 * password is read only inside SecretString::withValue, so it is never copied
 * into an ordinary String that outlives the call.
 */
class Argon2PasswordEncoder final : public DefaultObject, public PasswordEncoder {
public:
   /// @brief Hashes a password into a self-describing Argon2id string.
   String encode(const SecretString& rawPassword) const override;

   /// @brief Returns whether a password matches a stored hash.
   sbool matches(const SecretString& rawPassword, const String& encodedPassword) const override;

   /// @brief Returns whether a stored hash is not a valid Argon2id hash and should be replaced.
   sbool needsRehash(const String& encodedPassword) const override;

   /// @brief Returns "argon2id".
   String algorithmName() const override;
};
} // namespace com::example::auth::postgresdeployment

#endif // COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_ARGON2PASSWORDENCODER_HPP
