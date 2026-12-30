/*
 * Reads deployment example users, roles and permissions over SDBC.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/auth/postgresdeployment/UserAccountRepository.hpp"
#include "com/srishticpp/auth/AccountStatus.hpp"
#include "com/srishticpp/collection/HashSet.hpp"
#include "com/srishticpp/sdbc/Connection.hpp"
#include "com/srishticpp/sdbc/PreparedStatement.hpp"
#include "com/srishticpp/sdbc/ResultSet.hpp"
#include "com/srishticpp/lang/NativeObjects.hpp"
#include "com/srishticpp/lang/ScopedCloseable.hpp"

namespace com::example::auth::postgresdeployment {

using com::srishticpp::sdbc::Connection;
using com::srishticpp::sdbc::PreparedStatement;
using com::srishticpp::sdbc::ResultSet;

struct UserAccountRepository::Data {
   explicit Data(SafePointer<DataSource> dataSource)
      : dDataSource(NativeObjects::move(dataSource)) {
   }

   // DataSource::getConnection() is not const, and a lookup does not change the repository.

   mutable SafePointer<DataSource> dDataSource;
};

UserAccountRepository::UserAccountRepository(SafePointer<DataSource> dataSource)
   : mData(SafePointer<Data>::create(NativeObjects::move(dataSource))) {
}

SafePointer<UserAccount> UserAccountRepository::findByUsername(const String& username) const {
   // One row per (role, permission) pair; the loop below folds them back into sets.
   ScopedCloseable<Connection>        connection(mData->dDataSource->getConnection());
   ScopedCloseable<PreparedStatement> statement(
      connection->prepareStatement(
         "SELECT u.id::text AS user_id, u.username, u.password_hash, "_s +
         "u.enabled, u.locked, u.account_expired, u.credentials_expired, "_s +
         "r.name AS role_name, p.name AS permission_name "_s +
         "FROM users u "_s +
         "LEFT JOIN user_roles ur ON ur.user_id = u.id "_s +
         "LEFT JOIN roles r ON r.id = ur.role_id "_s +
         "LEFT JOIN role_permissions rp ON rp.role_id = r.id "_s +
         "LEFT JOIN permissions p ON p.id = rp.permission_id "_s +
         "WHERE u.username = ? ORDER BY r.name, p.name"_s));

   statement->setString(1_si, username);
   ScopedCloseable<ResultSet> rows(statement->executeQuery());
   if (!rows->next()) {
      return(SafePointer<UserAccount>());
   }

   const String        id           = rows->getString("user_id"_s);
   const String        accountName  = rows->getString("username"_s);
   const String        passwordHash = rows->getString("password_hash"_s);
   const AccountStatus status       = AccountStatus::builder()
                                      .enabled(rows->getBool("enabled"_s))
                                      .locked(rows->getBool("locked"_s))
                                      .accountExpired(rows->getBool("account_expired"_s))
                                      .credentialsExpired(rows->getBool("credentials_expired"_s))
                                      .build();
   HashSet<Role>       roles;
   HashSet<Permission> permissions;

   do {
      const String roleName = rows->getString("role_name"_s);
      if (!roleName.isNull()) {
         roles.add(Role(roleName));
      }
      const String permissionName = rows->getString("permission_name"_s);
      if (!permissionName.isNull()) {
         permissions.add(Permission(permissionName));
      }
   } while (rows->next());

   return(SafePointer<UserAccount>::create(id, accountName, passwordHash, status, roles, permissions));
}

sbool UserAccountRepository::isNull() const {
   return(!mData);
}
} // namespace com::example::auth::postgresdeployment
