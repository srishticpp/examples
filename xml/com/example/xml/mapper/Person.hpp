/*
 * XML mapper guide sample class declaration.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_XML_MAPPER_PERSON_HPP
#define COM_EXAMPLE_XML_MAPPER_PERSON_HPP

#include "com/example/xml/mapper/PersonStatus.hpp"

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/time/Date.hpp"

namespace com::example::xml::mapper {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::collection::ArrayList;
using com::srishticpp::time::Date;
/// @endcond

/**
 * @brief Sample bean the XML mapper guide writes to and reads from XML.
 * @since SCPP1.0
 *
 * @details Person exposes getter/setter pairs that Person.reflect.cpp maps to
 * the `<person>` element: the id as an attribute, the name, age, status and
 * formatted dates as elements, the access code through AccessCodeConverter,
 * and the tags as repeated `<tag>` elements. State lives in a shared private
 * Data holder, so copies of a Person are handles onto one record.
 *
 * @par Usage
 * @code
 * Person person("u-100"_s, "Grace Hopper"_s, 85_si);
 * person.setAccessCode("GH-85"_s);
 * // Written by the XML mapper as <person id="u-100"> with a
 * // <full-name>Grace Hopper</full-name> and <access-code>EMP-GH-85</access-code>.
 * @endcode
 */
class Person : public DefaultObject {
public:

   /**
    * @brief Creates an empty person: empty id and name, age 0, ACTIVE, born
    *        1970-01-01 and joined 2024-01-01 09:00:00 UTC.
    *
    * @par Usage
    * @code
    * Person person;
    * person.getStatus() == PersonStatus::ACTIVE;   // true
    * @endcode
    */
   Person();

   /**
    * @brief Creates a person with the given identity and age.
    * @param id Stable record id, written as the `id` attribute.
    * @param fullName Human-readable name.
    * @param age Age in years.
    *
    * @par Usage
    * @code
    * Person person("u-100"_s, "Grace Hopper"_s, 85_si);
    * person.getId();   // "u-100"
    * @endcode
    */
   Person(String id, String fullName, sint age);

   /**
    * @brief Releases this handle on the shared person record.
    */
   ~Person() override;

   /**
    * @brief Returns the stable record id.
    * @return The id; empty when none was set.
    */
   String getId() const;

   /**
    * @brief Replaces the stable record id.
    * @param value New id.
    */
   void setId(const String& value);

   /**
    * @brief Returns the human-readable name.
    * @return The name; empty when none was set.
    */
   String getFullName() const;

   /**
    * @brief Replaces the human-readable name.
    * @param value New name.
    */
   void setFullName(const String& value);

   /**
    * @brief Returns the age in years.
    * @return The age; 0 unless set.
    */
   sint getAge() const;

   /**
    * @brief Replaces the age in years.
    * @param value New age.
    */
   void setAge(sint value);

   /**
    * @brief Returns the lifecycle status.
    * @return The status; ACTIVE unless changed.
    */
   PersonStatus getStatus() const;

   /**
    * @brief Replaces the lifecycle status.
    * @param value New status.
    */
   void setStatus(PersonStatus value);

   /**
    * @brief Returns the date of birth.
    * @return The date; 1970-01-01 UTC unless set.
    */
   Date getDateOfBirth() const;

   /**
    * @brief Replaces the date of birth.
    * @param value New date of birth.
    */
   void setDateOfBirth(Date value);

   /**
    * @brief Returns the joining date and time.
    * @return The date; 2024-01-01 09:00:00 UTC unless set.
    */
   Date getJoiningDate() const;

   /**
    * @brief Replaces the joining date and time.
    * @param value New joining date.
    */
   void setJoiningDate(Date value);

   /**
    * @brief Returns the access code without its XML `EMP-` prefix.
    * @return The access code; empty when none was set.
    */
   String getAccessCode() const;

   /**
    * @brief Replaces the access code.
    * @param value New access code, without the `EMP-` prefix.
    */
   void setAccessCode(const String& value);

   /**
    * @brief Returns the tags.
    * @return The tags; empty when none were set.
    */
   ArrayList<String> getTags() const;

   /**
    * @brief Replaces the tags.
    * @param value New tags.
    */
   void setTags(const ArrayList<String>& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::xml::mapper

#endif // COM_EXAMPLE_XML_MAPPER_PERSON_HPP
