/*
 * XML mapper sample reflection metadata.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/xml/mapper/AccessCodeConverter.hpp"
#include "com/example/xml/mapper/Person.hpp"
#include "com/example/xml/mapper/PersonStatus.hpp"

#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/xml/XmlAnnotations.hpp"

using com::example::xml::mapper::AccessCodeConverter;
using com::example::xml::mapper::Person;

SR_CLASS(Person,
   SR_CLASS_ANNOTATIONS(
      SA_XmlRoot("person"),
      SA_Description("Sample object used by the XML mapper guide")
   ),
   SR_PROPERTY_READONLY(getId,
      SA_XmlAttribute("id")
   ),
   SR_PROPERTY(getFullName, setFullName,
      SA_XmlElement("full-name"),
      SA_XmlAlias("fullName"),
      SA_XmlRequired()
   ),
   SR_PROPERTY(getAge, setAge,
      SA_XmlElement("age"),
      SA_XmlDefaultValue("0")
   ),
   SR_PROPERTY(getStatus, setStatus,
      SA_XmlElement("status"),
      SA_XmlDefaultValue("ACTIVE")
   ),
   SR_PROPERTY(getDateOfBirth, setDateOfBirth,
      SA_XmlElement("date-of-birth"),
      SA_XmlFormat("yyyy-MM-dd")
   ),
   SR_PROPERTY(getJoiningDate, setJoiningDate,
      SA_XmlElement("joining-date"),
      SA_XmlFormat("yyyy-MM-dd HH:mm:ss")
   ),
   SR_PROPERTY(getAccessCode, setAccessCode,
      SA_XmlElement("access-code"),
      SA_XmlSerialize(AccessCodeConverter),
      SA_XmlDeserialize(AccessCodeConverter)
   ),
   SR_PROPERTY(getTags, setTags,
      SA_XmlElement("tag")
   ),
   SR_CONSTRUCTOR((String, String, sint),
      SA_Param(0, "id"),
      SA_Param(1, "fullName"),
      SA_Param(2, "age"),
      SA_XmlParam(1, "full-name"),
      SA_XmlParamAlias(1, "fullName")
   )
);
