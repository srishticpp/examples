/*
 * JSON mapper guide sample class declaration.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_JSON_MAPPER_PERSON_HPP
#define COM_EXAMPLE_JSON_MAPPER_PERSON_HPP

#include "com/example/json/mapper/PersonStatus.hpp"

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/time/Date.hpp"

namespace com::example::json::mapper {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::collection::ArrayList;
using com::srishticpp::time::Date;
/// @endcond

/**
 * @brief A person record mapped to and from JSON by the JSON mapper guide.
 *
 * Person.reflect.cpp maps the properties to snake_case JSON names in a fixed
 * order: id (read-only), full_name (required, alias fullName), age (default 0),
 * status (default ACTIVE), date_of_birth (yyyy-MM-dd), joining_date
 * (yyyy-MM-dd HH:mm:ss), access_code (converted by AccessCodeConverter and
 * omitted when null) and tags (omitted when empty). The three-argument
 * constructor is the JSON creator. Copies share one state: a setter called
 * through one handle is seen through every copy. Not synchronized.
 *
 * @par Usage
 * @code
 * Person person("u-002"_s, "Grace Hopper"_s, 85_si);
 * person.setStatus(PersonStatus::ACTIVE);
 * JsonMapper::toJson(person);   // {"id":"u-002","full_name":"Grace Hopper","age":85,...}
 * Person copy = JsonMapper::fromJson<Person>(JsonMapper::toJson(person));
 * copy.getFullName();           // "Grace Hopper"
 * @endcode
 *
 * @since SCPP1.0
 */
class Person : public DefaultObject {
public:

   /**
    * @brief Creates a person with every property at its default.
    *
    * @par Usage
    * @code
    * Person person;
    * person.getAge();   // 0
    * @endcode
    */
   Person();

   /**
    * @brief Creates a person with an id, a name and an age; the JSON creator.
    *
    * @param id the person's identifier
    * @param fullName the person's full name
    * @param age the person's age in years
    *
    * @par Usage
    * @code
    * Person person("u-002"_s, "Grace Hopper"_s, 85_si);
    * person.getFullName();   // "Grace Hopper"
    * @endcode
    */
   Person(String id, String fullName, sint age);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~Person() override;

   /**
    * @brief Returns the identifier.
    *
    * @return the identifier
    */
   String getId() const;

   /**
    * @brief Sets the identifier.
    *
    * @param value the new value
    */
   void setId(const String& value);

   /**
    * @brief Returns the full name.
    *
    * @return the full name
    */
   String getFullName() const;

   /**
    * @brief Sets the full name.
    *
    * @param value the new value
    */
   void setFullName(const String& value);

   /**
    * @brief Returns the age in years.
    *
    * @return the age in years
    */
   sint getAge() const;

   /**
    * @brief Sets the age in years.
    *
    * @param value the new value
    */
   void setAge(sint value);

   /**
    * @brief Returns the account status.
    *
    * @return the account status
    */
   PersonStatus getStatus() const;

   /**
    * @brief Sets the account status.
    *
    * @param value the new value
    */
   void setStatus(PersonStatus value);

   /**
    * @brief Returns the date of birth.
    *
    * @return the date of birth
    */
   Date getDateOfBirth() const;

   /**
    * @brief Sets the date of birth.
    *
    * @param value the new value
    */
   void setDateOfBirth(Date value);

   /**
    * @brief Returns the joining date and time.
    *
    * @return the joining date and time
    */
   Date getJoiningDate() const;

   /**
    * @brief Sets the joining date and time.
    *
    * @param value the new value
    */
   void setJoiningDate(Date value);

   /**
    * @brief Returns the access code, without the EMP- prefix JSON carries.
    *
    * @return the access code, without the EMP- prefix JSON carries
    */
   String getAccessCode() const;

   /**
    * @brief Sets the access code, without the EMP- prefix JSON carries.
    *
    * @param value the new value
    */
   void setAccessCode(const String& value);

   /**
    * @brief Returns the tags.
    *
    * @return the tags
    */
   ArrayList<String> getTags() const;

   /**
    * @brief Sets the tags.
    *
    * @param value the new value
    */
   void setTags(const ArrayList<String>& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::json::mapper

#endif // COM_EXAMPLE_JSON_MAPPER_PERSON_HPP
