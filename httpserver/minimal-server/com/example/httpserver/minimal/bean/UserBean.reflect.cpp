/*
 * JSON mapping for the user response bean.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/httpserver/minimal/bean/UserBean.hpp"

#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::httpserver::minimal::bean::UserBean;
using namespace com::srishticpp::lang;

SR_CLASS(UserBean,
   SR_CLASS_ANNOTATIONS(
      SA_Description("A user response bean")
   ),
   SR_PROPERTY(getId, setId,
      SA_JsonProperty("id"),
      SA_JsonPropertyIndex(0)
   ),
   SR_PROPERTY(getName, setName,
      SA_JsonProperty("name"),
      SA_JsonPropertyIndex(1)
   ),
   SR_PROPERTY(getRole, setRole,
      SA_JsonProperty("role"),
      SA_JsonPropertyIndex(2)
   )
);
