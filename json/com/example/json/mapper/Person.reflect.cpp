/*
 * JSON mapper sample reflection metadata.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/json/mapper/AccessCodeConverter.hpp"
#include "com/example/json/mapper/Person.hpp"
#include "com/example/json/mapper/PersonStatus.hpp"

#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::json::mapper::AccessCodeConverter;
using com::example::json::mapper::Person;

SR_CLASS(Person,
   SR_CLASS_ANNOTATIONS(
      SA_Description("Sample object used by the JSON mapper guide")
   ),
   SR_PROPERTY_READONLY(getId,
      SA_JsonProperty("id"),
      SA_JsonPropertyIndex(0)
   ),
   SR_PROPERTY(getFullName, setFullName,
      SA_JsonProperty("full_name"),
      SA_JsonAliasProperty("fullName"),
      SA_JsonRequiredProperty(),
      SA_JsonPropertyIndex(1)
   ),
   SR_PROPERTY(getAge, setAge,
      SA_JsonProperty("age"),
      SA_JsonDefaultValueProperty("0"),
      SA_JsonPropertyIndex(2)
   ),
   SR_PROPERTY(getStatus, setStatus,
      SA_JsonProperty("status"),
      SA_JsonDefaultValueProperty("ACTIVE"),
      SA_JsonPropertyIndex(3)
   ),
   SR_PROPERTY(getDateOfBirth, setDateOfBirth,
      SA_JsonProperty("date_of_birth"),
      SA_JsonFormatProperty("yyyy-MM-dd"),
      SA_JsonPropertyIndex(4)
   ),
   SR_PROPERTY(getJoiningDate, setJoiningDate,
      SA_JsonProperty("joining_date"),
      SA_JsonFormatProperty("yyyy-MM-dd HH:mm:ss"),
      SA_JsonPropertyIndex(5)
   ),
   SR_PROPERTY(getAccessCode, setAccessCode,
      SA_JsonProperty("access_code"),
      SA_JsonSerializeProperty(AccessCodeConverter),
      SA_JsonDeserializeProperty(AccessCodeConverter),
      SA_JsonIncludeProperty("NON_NULL"),
      SA_JsonPropertyIndex(6)
   ),
   SR_PROPERTY(getTags, setTags,
      SA_JsonProperty("tags"),
      SA_JsonIncludeProperty("NON_EMPTY"),
      SA_JsonPropertyIndex(7)
   ),
   SR_CONSTRUCTOR((String, String, sint),
      SA_Param(0, "id"),
      SA_Param(1, "fullName"),
      SA_Param(2, "age"),
      SA_JsonParam(1, "full_name"),
      SA_JsonParamAlias(1, "fullName")
   )
);
