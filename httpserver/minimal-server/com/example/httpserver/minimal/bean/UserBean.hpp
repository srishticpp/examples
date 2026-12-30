/*
 * HTTP/JSON representation of a user in the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_BEAN_USERBEAN_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_BEAN_USERBEAN_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/example/httpserver/minimal/entity/UserEntity.hpp"

namespace com::example::httpserver::minimal::bean {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::example::httpserver::minimal::entity::UserEntity;
/// @endcond

/**
 * @brief HTTP/JSON representation of a user: {"id","name","role"}.
 *
 * The bean the REST layer returns, serialized by JsonMapper through
 * UserBean.reflect.cpp. populateBean() and getEntity() convert to and from the
 * persistence UserEntity, so the wire shape and the table shape can evolve
 * separately. Copies share one state: a setter called through one handle is
 * seen through every copy. Not synchronized; build a bean on one thread.
 *
 * @par Usage
 * @code
 * UserEntity entity;
 * entity.setId(7_sl);
 * entity.setName("Ada"_s);
 * entity.setRole("editor"_s);
 * UserBean bean = UserBean::populateBean(entity);
 * bean.getName();               // "Ada"
 * bean.getEntity().getId();     // 7
 * @endcode
 *
 * @since SCPP1.0
 */
class UserBean : public DefaultObject {
public:

   /**
    * @brief Creates an empty UserBean with every property at its default.
    *
    * @par Usage
    * @code
    * UserBean bean;
    * bean.getId();   // 0
    * @endcode
    */
   UserBean();

   /**
    * @brief Creates a null-state UserBean, as collections of the type require.
    *
    * @param nullToken the null token, snull
    */
   UserBean(snull nullToken); // null-state (required in collections)

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UserBean() override;

   /**
    * @brief Creates a bean carrying the id, name and role of an entity.
    *
    * @param entity the persistence entity to copy from
    * @return a new bean holding the entity's values
    *
    * @par Usage
    * @code
    * UserEntity entity;
    * entity.setName("Ada"_s);
    * UserBean::populateBean(entity).getName();   // "Ada"
    * @endcode
    */
   static UserBean populateBean(const UserEntity& entity);

   /**
    * @brief Creates a persistence entity carrying this bean's id, name and role.
    *
    * @return a new entity holding this bean's values
    * @throws NullPointerException if this bean is null
    */
   UserEntity getEntity() const;

   /**
    * @brief Returns the user id.
    *
    * @return the user id
    */
   slong getId() const;

   /**
    * @brief Sets the user id.
    *
    * @param value the new value
    */
   void setId(slong value);

   /**
    * @brief Returns the user name.
    *
    * @return the user name
    */
   String getName() const;

   /**
    * @brief Sets the user name.
    *
    * @param value the new value
    */
   void setName(const String& value);

   /**
    * @brief Returns the user role.
    *
    * @return the user role
    */
   String getRole() const;

   /**
    * @brief Sets the user role.
    *
    * @param value the new value
    */
   void setRole(const String& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
}  // namespace com::example::httpserver::minimal::bean

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_BEAN_USERBEAN_HPP
