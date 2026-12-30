/*
 * ORM entity for one row of the user table in the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_ENTITY_USERENTITY_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_ENTITY_USERENTITY_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::httpserver::minimal::entity {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Flat ORM entity for one row in the user table.
 *
 * Mapped to the table "user" by UserEntity.reflect.cpp: the id column is the
 * database-generated primary key, and a fresh entity carries id 0 until it is
 * persisted. A missing row is represented by the null-state entity, which is
 * what UserRepository::findById() returns when nothing matches. Copies share
 * one state. Not synchronized.
 *
 * @par Usage
 * @code
 * UserEntity entity;
 * entity.setName("Grace"_s);
 * entity.setRole("viewer"_s);
 * entity.getId();                 // 0 until the entity is persisted
 * UserEntity(null).isNull();      // true
 * @endcode
 *
 * @since SCPP1.0
 */
class UserEntity : public DefaultObject {
public:

   /**
    * @brief Creates an empty UserEntity with every property at its default.
    *
    * @par Usage
    * @code
    * UserEntity entity;
    * entity.getId();   // 0: not yet persisted
    * @endcode
    */
   UserEntity();

   /**
    * @brief Creates a null-state UserEntity.
    *
    * @param nullToken the null token, snull
    */
   UserEntity(snull nullToken);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UserEntity() override;

   /**
    * @brief Returns the primary key, 0 before the row is inserted.
    *
    * @return the primary key, 0 before the row is inserted
    */
   slong getId() const;

   /**
    * @brief Sets the primary key, 0 before the row is inserted.
    *
    * @param value the new value
    */
   void setId(slong value);

   /**
    * @brief Returns the value of the name column.
    *
    * @return the value of the name column
    */
   String getName() const;

   /**
    * @brief Sets the value of the name column.
    *
    * @param value the new value
    */
   void setName(const String& value);

   /**
    * @brief Returns the value of the role column.
    *
    * @return the value of the role column
    */
   String getRole() const;

   /**
    * @brief Sets the value of the role column.
    *
    * @param value the new value
    */
   void setRole(const String& value);

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::httpserver::minimal::entity

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_ENTITY_USERENTITY_HPP
