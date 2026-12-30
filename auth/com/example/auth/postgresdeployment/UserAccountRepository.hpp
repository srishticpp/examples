/*
 * Reads deployment example users, roles and permissions over SDBC.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_USERACCOUNTREPOSITORY_HPP
#define COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_USERACCOUNTREPOSITORY_HPP

#include "com/example/auth/postgresdeployment/UserAccount.hpp"
#include "com/srishticpp/sdbc/DataSource.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::auth::postgresdeployment {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::sdbc::DataSource;
/// @endcond

/**
 * @brief Loads a UserAccount, with its roles and permissions, from the schema in
 * schema.sql through any SDBC DataSource.
 *
 * Each lookup borrows one connection and closes it before returning. Copies
 * share one data source.
 */
class UserAccountRepository final : public DefaultObject {
public:

   /**
    * @brief Creates a repository over a data source.
    *
    * @param dataSource where connections come from
    */
   explicit UserAccountRepository(SafePointer<DataSource> dataSource);

   /**
    * @brief Finds the account with a login name.
    *
    * @param username the login name to look up
    * @return the account, or a null handle when no user has that name
    */
   SafePointer<UserAccount> findByUsername(const String& username) const;

   /// @brief Returns whether this repository has no data source.
   sbool isNull() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::auth::postgresdeployment

#endif // COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_USERACCOUNTREPOSITORY_HPP
