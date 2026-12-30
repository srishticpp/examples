/*
 * ORM mapping for the user entity.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/httpserver/minimal/entity/UserEntity.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/sdbc/orm/OrmAnnotations.hpp"

using com::example::httpserver::minimal::entity::UserEntity;

SR_CLASS(UserEntity,
   SR_CLASS_ANNOTATIONS(
      SA_Description("A user persistence entity"),
      SA_Entity(),
      SA_Table("user")
   ),
   SR_PROPERTY(getId, setId,
      SA_Id(),
      SA_Column("id"),
      SA_GeneratedValue()
   ),
   SR_PROPERTY(getName, setName,
      SA_Column("name")
   ),
   SR_PROPERTY(getRole, setRole,
      SA_Column("role")
   )
);
