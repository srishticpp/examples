/*
 * PasswordEncoder backed by the crypto module Argon2id hash.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/auth/postgresdeployment/Argon2PasswordEncoder.hpp"
#include "com/srishticpp/crypto/PasswordHash.hpp"

namespace com::example::auth::postgresdeployment {

using com::srishticpp::crypto::PasswordHash;

String Argon2PasswordEncoder::encode(const SecretString& rawPassword) const {
   return(rawPassword.withValue([](const String& value) {
         return (PasswordHash::hash(value));
      }));
}

sbool Argon2PasswordEncoder::matches(const SecretString& rawPassword, const String& encodedPassword) const {
   return(rawPassword.withValue([&](const String& value) {
         return (PasswordHash::verify(value, encodedPassword));
      }));
}

sbool Argon2PasswordEncoder::needsRehash(const String& encodedPassword) const {
   return(!PasswordHash::isValid(encodedPassword));
}

String Argon2PasswordEncoder::algorithmName() const {
   return("argon2id"_s);
}
} // namespace com::example::auth::postgresdeployment
