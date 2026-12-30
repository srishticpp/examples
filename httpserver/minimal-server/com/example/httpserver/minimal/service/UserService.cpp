// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/service/UserService.hpp"

namespace com::example::httpserver::minimal::service {

struct UserService::Data {
   Data(const UserRepository& users, const TransactionTemplate& transactions)
      : dUsers(users),
      dTransactions(transactions) {
   }

   UserRepository      dUsers;
   TransactionTemplate dTransactions;
};

UserService::UserService(const UserRepository& users, const TransactionTemplate& transactions)
   : mData(SafePointer<Data>::create(users, transactions)) {
}

UserService::~UserService() = default;

ArrayList<UserEntity> UserService::findAll() const {
   return(mData->dTransactions.execute([&]() {
         return mData->dUsers.findAll();
      }));
}

UserEntity UserService::findById(slong id) const {
   return(mData->dTransactions.execute([&]() {
         return mData->dUsers.findById(id);
      }));
}

UserEntity UserService::insert(UserEntity entity) const {
   return(mData->dTransactions.execute([&]() {
         return mData->dUsers.insert(entity);
      }));
}

UserEntity UserService::update(UserEntity entity) const {
   return(mData->dTransactions.execute([&]() {
         return mData->dUsers.update(entity);
      }));
}

UserEntity UserService::save(UserEntity entity) const {
   return(mData->dTransactions.execute([&]() {
         return mData->dUsers.save(entity);
      }));
}

sbool UserService::remove(slong id) const {
   return(mData->dTransactions.execute([&]() {
         return mData->dUsers.remove(id);
      }));
}
} // namespace com::example::httpserver::minimal::service
