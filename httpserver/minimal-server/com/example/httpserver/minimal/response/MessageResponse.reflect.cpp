/*
 * JSON mapping for the MessageResponse DTO.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/httpserver/minimal/response/MessageResponse.hpp"

#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::httpserver::minimal::response::MessageResponse;
using com::srishticpp::lang::String;

SR_CLASS(MessageResponse,
   SR_CLASS_ANNOTATIONS(
      SA_Description("Simple message envelope: {\"message\": \"...\"}")
   ),
   SR_PROPERTY(getMessage, setMessage,
      SA_JsonProperty("message"),
      SA_JsonPropertyIndex(0)
   ),
   SR_CONSTRUCTOR((String),
      SA_Param(0, "message")
   )
);
