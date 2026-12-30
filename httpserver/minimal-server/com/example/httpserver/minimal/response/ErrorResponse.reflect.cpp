/*
 * JSON mapping for the ErrorResponse DTO.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/httpserver/minimal/response/ErrorResponse.hpp"

#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::httpserver::minimal::response::ErrorResponse;
using com::srishticpp::lang::String;

SR_CLASS(ErrorResponse,
   SR_CLASS_ANNOTATIONS(
      SA_Description("Error envelope: {\"error\": \"...\"}")
   ),
   SR_PROPERTY(getError, setError,
      SA_JsonProperty("error"),
      SA_JsonPropertyIndex(0)
   ),
   SR_CONSTRUCTOR((String),
      SA_Param(0, "error")
   )
);
