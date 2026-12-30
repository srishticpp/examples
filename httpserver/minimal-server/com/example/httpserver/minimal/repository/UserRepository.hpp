/*
 * User data access for the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_REPOSITORY_USER_REPOSITORY_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_REPOSITORY_USER_REPOSITORY_HPP

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/sdbc/context/TransactionalEntityManager.hpp"
#include "com/example/httpserver/minimal/entity/UserEntity.hpp"

namespace com::example::httpserver::minimal::repository {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::collection::ArrayList;
using com::srishticpp::sdbc::context::TransactionalEntityManager;
using com::example::httpserver::minimal::entity::UserEntity;
/// @endcond

/**
 * @brief User data access over the container-managed, transaction-aware EntityManager facade.
 *
 * A stateless value bean the ApplicationContext constructs with a
 * TransactionalEntityManager. Inside a TransactionTemplate::execute() on the
 * calling thread every operation reuses the transaction's pinned pooled
 * connection; outside a transaction each operation borrows and returns a pooled
 * connection on its own. It takes no locks and owns no connection --
 * concurrency is handled by the pool and the per-thread transaction binding --
 * so one instance serves every thread. Its one dependency lives in a private
 * Data holder that copies share.
 *
 * @par Usage
 * @code
 * const UserRepository users = context.get<UserRepository>();
 * UserEntity entity;
 * entity.setName("Ada"_s);
 * entity.setRole("editor"_s);
 * UserEntity saved = users.save(entity);   // id 0, so it is inserted
 * users.findById(saved.getId()).getName(); // "Ada"
 * users.findById(-1_sl).isNull();          // true
 * @endcode
 *
 * @since SCPP1.0
 */
class UserRepository final : public DefaultObject {
public:

   /**
    * @brief Creates the repository; called by the ApplicationContext.
    *
    * @param entities the transaction-aware entity manager every operation uses
    *
    * @par Usage
    * @code
    * const UserRepository users = context.get<UserRepository>();   // built by the container
    * @endcode
    */
   explicit UserRepository(const TransactionalEntityManager& entities);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UserRepository() override;

   /**
    * @brief Returns all users, ordered by id.
    *
    * @return every stored user
    */
   ArrayList<UserEntity> findAll() const;

   /**
    * @brief Finds the user with an id.
    *
    * @param id the id to look up
    * @return the entity, or a null-state UserEntity when none matches
    *
    * @par Usage
    * @code
    * users.findById(1_sl).getName();   // "Maya" once the demo users are seeded
    * users.findById(99_sl).isNull();   // true
    * @endcode
    */
   UserEntity findById(slong id) const;

   /**
    * @brief Inserts an entity and assigns its database-generated id.
    *
    * @param entity the entity to insert
    * @return the entity, now carrying its generated id
    *
    * @par Usage
    * @code
    * UserEntity entity;
    * entity.setName("Linus"_s);
    * entity.setRole("viewer"_s);
    * users.insert(entity).getId() > 0_sl;   // true
    * @endcode
    */
   UserEntity insert(UserEntity entity) const;

   /**
    * @brief Updates the stored row of an entity.
    *
    * @param entity the entity carrying the id of the row and its new values
    * @return the entity, or a null-state UserEntity when its id does not exist
    *
    * @par Usage
    * @code
    * UserEntity entity = users.findById(2_sl);
    * entity.setRole("admin"_s);
    * users.update(entity).getRole();   // "admin"
    * @endcode
    */
   UserEntity update(UserEntity entity) const;

   /**
    * @brief Inserts an entity whose id is zero; otherwise updates the existing row.
    *
    * @param entity the entity to save
    * @return the result of insert() or update()
    *
    * @par Usage
    * @code
    * UserEntity entity;
    * entity.setName("Linus"_s);
    * entity.setRole("viewer"_s);
    * users.save(entity);   // id 0, so inserted
    * @endcode
    */
   UserEntity save(UserEntity entity) const;

   /**
    * @brief Removes the user with an id.
    *
    * @param id the id of the user to remove
    * @return true when such a user existed and was removed
    *
    * @par Usage
    * @code
    * users.remove(3_sl);   // true
    * users.remove(3_sl);   // false: already gone
    * @endcode
    */
   sbool remove(slong id) const;

private:
   struct Data;

   SafePointer<Data> mData;
};
}  // namespace com::example::httpserver::minimal::repository

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_REPOSITORY_USER_REPOSITORY_HPP
