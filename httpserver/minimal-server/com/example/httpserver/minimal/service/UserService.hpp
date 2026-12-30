/*
 * Transactional user service of the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_SERVICE_USERSERVICE_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_SERVICE_USERSERVICE_HPP

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/context/ContextBean.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/sdbc/context/TransactionTemplate.hpp"
#include "com/example/httpserver/minimal/entity/UserEntity.hpp"
#include "com/example/httpserver/minimal/repository/UserRepository.hpp"

namespace com::example::httpserver::minimal::service {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::collection::ArrayList;
using com::srishticpp::context::ContextBean;
using com::srishticpp::sdbc::context::TransactionTemplate;
using com::example::httpserver::minimal::entity::UserEntity;
using com::example::httpserver::minimal::repository::UserRepository;
/// @endcond

/**
 * @brief Transactional business operations for users.
 *
 * A value bean constructed by the ApplicationContext with the repository and
 * the TransactionTemplate. The service owns the transaction boundary: every
 * operation runs inside execute(), so all repository calls it makes share one
 * pinned pooled connection and commit (or roll back) together. Handlers hold
 * an injected copy; copies share the private Data holder, so one service
 * serves all requests.
 *
 * The ContextBean mixin additionally exposes UserService::getInstance(): once
 * MinimalServer installs the context as the process-wide default, plain
 * non-managed code (see handler/HelloHandler.cpp) can reach this bean without
 * injection plumbing.
 *
 * @par Usage
 * @code
 * context.installAsDefault();
 * const UserService users = UserService::getInstance();
 * UserEntity entity;
 * entity.setName("Grace"_s);
 * entity.setRole("viewer"_s);
 * users.insert(entity).getId() > 0_sl;   // true: the id is generated
 * users.remove(-1_sl);                   // false: no such user
 * @endcode
 *
 * @since SCPP1.0
 */
class UserService final : public DefaultObject, public ContextBean<UserService> {
public:

   /**
    * @brief Creates the service; called by the ApplicationContext.
    *
    * @param users the repository every operation delegates to
    * @param transactions the template that opens each operation's transaction
    *
    * @par Usage
    * @code
    * const UserService users = context.get<UserService>();   // built by the container
    * @endcode
    */
   UserService(const UserRepository& users, const TransactionTemplate& transactions);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UserService() override;

   /**
    * @brief Returns all users, ordered by id, in one transaction.
    *
    * @return every stored user
    */
   ArrayList<UserEntity> findAll() const;

   /**
    * @brief Finds the user with an id, in one transaction.
    *
    * @param id the id to look up
    * @return the entity, or a null-state UserEntity when none matches
    *
    * @par Usage
    * @code
    * users.findById(1_sl).getName();   // "Maya" once the demo users are seeded
    * @endcode
    */
   UserEntity findById(slong id) const;

   /**
    * @brief Inserts an entity in one transaction.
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
    * @brief Updates an entity's row in one transaction.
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
    * @brief Inserts an entity whose id is zero, otherwise updates it, in one transaction.
    *
    * @param entity the entity to save
    * @return the saved entity, or a null-state UserEntity when an update found no row
    *
    * @par Usage
    * @code
    * UserEntity entity;
    * entity.setName("Linus"_s);
    * entity.setRole("viewer"_s);
    * users.save(entity).getId() > 0_sl;   // true: id 0, so inserted
    * @endcode
    */
   UserEntity save(UserEntity entity) const;

   /**
    * @brief Removes the user with an id, in one transaction.
    *
    * @param id the id of the user to remove
    * @return true when such a user existed and was removed
    *
    * @par Usage
    * @code
    * users.remove(3_sl);    // true
    * users.remove(99_sl);   // false: no such user
    * @endcode
    */
   sbool remove(slong id) const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::httpserver::minimal::service

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_SERVICE_USERSERVICE_HPP
