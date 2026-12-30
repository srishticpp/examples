/*
 * XML mapper guide custom property converter implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/xml/mapper/AccessCodeConverter.hpp"

namespace com::example::xml::mapper {

String AccessCodeConverter::toXml(const Any& value,
                                  const reflect::TypeDescriptor& declaredType) const {
   (void)declaredType;
   const String code = value.get<String>();

   if (code.isEmpty()) {
      return(String::EMPTY);
   }
   return("EMP-"_s + code);
}

Any AccessCodeConverter::fromXml(const String& value,
                                 const reflect::TypeDescriptor& declaredType) const {
   (void)declaredType;

   if (value.startsWith("EMP-"_s)) {
      return(Any::of(value.substring(4_si)));
   }
   return(Any::of(value));
}
} // namespace com::example::xml::mapper
