/*
 * JSON mapping for the UserResponse DTO.
 * The nested UserBean is serialized through the registration in
 * bean/UserBean.reflect.cpp, which the same program compiles.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/httpserver/minimal/response/UserResponse.hpp"

#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::httpserver::minimal::response::UserResponse;

SR_CLASS(UserResponse,
   SR_CLASS_ANNOTATIONS(
      SA_Description("Response envelope wrapping a single user")
   ),
   SR_PROPERTY(getUser, setUser,
      SA_JsonProperty("user"),
      SA_JsonPropertyIndex(0)
   )
);
