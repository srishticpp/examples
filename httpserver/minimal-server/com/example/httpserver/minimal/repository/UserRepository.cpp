// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/repository/UserRepository.hpp"

#include "com/example/httpserver/minimal/entity/UserEntity.hpp"

namespace com::example::httpserver::minimal::repository {

struct UserRepository::Data {
   explicit Data(const TransactionalEntityManager& entities)
      : dEntities(entities) {
   }

   TransactionalEntityManager dEntities;
};

UserRepository::UserRepository(const TransactionalEntityManager& entities)
   : mData(SafePointer<Data>::create(entities)) {
}

UserRepository::~UserRepository() = default;

ArrayList<UserEntity> UserRepository::findAll() const {
   return(mData->dEntities.query<UserEntity>("SELECT id, name, role FROM user ORDER BY id"_s));
}

UserEntity UserRepository::findById(slong id) const {
   // A missing row is already the entity's null state: nothing to unwrap.
   return(mData->dEntities.find<UserEntity, slong>(id));
}

UserEntity UserRepository::insert(UserEntity entity) const {
   mData->dEntities.persist(entity);
   return(entity);
}

UserEntity UserRepository::update(UserEntity entity) const {
   const UserEntity existing = findById(entity.getId());

   if (existing.isNull()) {
      return(UserEntity(null));
   }
   mData->dEntities.update(entity);
   return(entity);
}

UserEntity UserRepository::save(UserEntity entity) const {
   if (entity.getId() == 0_sl) {
      return(insert(entity));
   }
   return(update(entity));
}

sbool UserRepository::remove(slong id) const {
   UserEntity existing = findById(id);

   if (existing.isNull()) {
      return(false);
   }
   return(mData->dEntities.remove(existing) > 0_sl);
}
}  // namespace com::example::httpserver::minimal::repository
