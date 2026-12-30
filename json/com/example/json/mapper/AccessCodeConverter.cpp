/*
 * JSON mapper guide custom property converter implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/json/mapper/AccessCodeConverter.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::json::mapper {

using com::srishticpp::json::Json;

JsonElement AccessCodeConverter::toJson(const Any& value,
                                        const reflect::TypeDescriptor& declaredType) const {
   (void)declaredType;
   const String code = value.get<String>();

   if (code.isEmpty()) {
      return(JsonElement(Json::nullValue()));
   }
   return(JsonElement(Json::of("EMP-"_s + code)));
}

Any AccessCodeConverter::fromJson(const JsonElement& value,
                                  const reflect::TypeDescriptor& declaredType) const {
   (void)declaredType;
   String text = value.asString();

   if (text.startsWith("EMP-"_s)) {
      return(Any::of(text.substring(4_si)));
   }
   return(Any::of(text));
}
} // namespace com::example::json::mapper
