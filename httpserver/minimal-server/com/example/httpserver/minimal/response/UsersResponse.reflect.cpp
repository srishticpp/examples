/*
 * JSON mapping for the UsersResponse DTO.
 * Each element is serialized through the registration in
 * bean/UserBean.reflect.cpp, which the same program compiles.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/httpserver/minimal/response/UsersResponse.hpp"

#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::httpserver::minimal::response::UsersResponse;

SR_CLASS(UsersResponse,
   SR_CLASS_ANNOTATIONS(
      SA_Description("Response envelope wrapping a list of users")
   ),
   SR_PROPERTY(getUsers, setUsers,
      SA_JsonProperty("users"),
      SA_JsonPropertyIndex(0)
   )
);
