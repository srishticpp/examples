/*
 * A user row read from the deployment example database.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_USERACCOUNT_HPP
#define COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_USERACCOUNT_HPP

#include "com/srishticpp/auth/AccountStatus.hpp"
#include "com/srishticpp/auth/Permission.hpp"
#include "com/srishticpp/auth/Role.hpp"
#include "com/srishticpp/collection/HashSet.hpp"
#include "com/srishticpp/collection/Set.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::auth::postgresdeployment {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::auth::AccountStatus;
using com::srishticpp::auth::Permission;
using com::srishticpp::auth::Role;
using com::srishticpp::collection::HashSet;
using com::srishticpp::collection::Set;
/// @endcond

/**
 * @brief One user account as UserAccountRepository reads it: identity, password
 * hash, account status, and the roles and permissions its roles grant.
 *
 * Immutable once built. Copies share one state. toString() redacts the
 * password hash, so an account can be logged without leaking it.
 */
class UserAccount final : public DefaultObject {
public:

   /**
    * @brief Creates an account from the values read from the database.
    *
    * @param id the user's database id
    * @param username the login name
    * @param passwordHash the stored Argon2id hash
    * @param status whether the account is enabled, locked or expired
    * @param roles the roles granted to the user (copied)
    * @param permissions the permissions those roles grant (copied)
    */
   UserAccount(String id, String username, String passwordHash, AccountStatus status,
               const Set<Role>& roles, const Set<Permission>& permissions);

   /// @brief Returns the user's database id.
   String id() const;

   /// @brief Returns the login name.
   String username() const;

   /// @brief Returns the stored password hash.
   String passwordHash() const;

   /// @brief Returns the account status.
   AccountStatus status() const;

   /// @brief Returns the granted roles.
   HashSet<Role> roles() const;

   /// @brief Returns the permissions the granted roles carry.
   HashSet<Permission> permissions() const;

   /// @brief Returns false: an account is never in the null state once built.
   sbool isNull() const override;

   /// @brief Describes the account with its password hash redacted.
   String toString() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::auth::postgresdeployment

#endif // COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_USERACCOUNT_HPP
