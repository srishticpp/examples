/*
 * A user row read from the deployment example database.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/auth/postgresdeployment/UserAccount.hpp"
#include "com/srishticpp/lang/NativeObjects.hpp"

namespace com::example::auth::postgresdeployment {

struct UserAccount::Data {
   Data(String id, String username, String passwordHash, AccountStatus status,
        const Set<Role>& roles, const Set<Permission>& permissions)
      : dId(NativeObjects::move(id)),
      dUsername(NativeObjects::move(username)),
      dPasswordHash(NativeObjects::move(passwordHash)),
      dStatus(NativeObjects::move(status)),
      dRoles(roles),
      dPermissions(permissions) {
   }

   String              dId;
   String              dUsername;
   String              dPasswordHash;
   AccountStatus       dStatus;
   HashSet<Role>       dRoles;
   HashSet<Permission> dPermissions;
};

UserAccount::UserAccount(String id, String username, String passwordHash, AccountStatus status,
                         const Set<Role>& roles, const Set<Permission>& permissions)
   : mData(SafePointer<Data>::create(NativeObjects::move(id), NativeObjects::move(username),
                                     NativeObjects::move(passwordHash), NativeObjects::move(status),
                                     roles, permissions)) {
}

String UserAccount::id() const {
   return(mData->dId);
}

String UserAccount::username() const {
   return(mData->dUsername);
}

String UserAccount::passwordHash() const {
   return(mData->dPasswordHash);
}

AccountStatus UserAccount::status() const {
   return(mData->dStatus);
}

HashSet<Role> UserAccount::roles() const {
   return(mData->dRoles);
}

HashSet<Permission> UserAccount::permissions() const {
   return(mData->dPermissions);
}

sbool UserAccount::isNull() const {
   return(!mData);
}

String UserAccount::toString() const {
   if (isNull()) {
      return(String::NULLSTR);
   }
   return(String::format("UserAccount{{id={},username={},passwordHash=[REDACTED]}}"_s,
                         mData->dId, mData->dUsername));
}
} // namespace com::example::auth::postgresdeployment
