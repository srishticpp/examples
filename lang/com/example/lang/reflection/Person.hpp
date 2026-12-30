/*
 * Reflection guide sample class declaration.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_REFLECTION_PERSON_HPP
#define COM_EXAMPLE_LANG_REFLECTION_PERSON_HPP

#include "com/example/lang/reflection/PersonStatus.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::lang::reflection {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Sample bean the reflection guide inspects, constructs and mutates.
 * @since SCPP1.0
 *
 * @details Person carries an id, a display name, an age, a lifecycle status
 * and a list of aliases, exposed as getter/setter pairs so Person.reflect.cpp
 * can register them as reflected properties. State lives in a shared private
 * Data holder, so copies of a Person are handles onto one record.
 *
 * @par Usage
 * @code
 * Person person("u-001"_s, "Ada Lovelace"_s, 36_si);
 * person.describe();                    // "Ada Lovelace (#u-001)"
 * Class::of<Person>().getSimpleName();  // "Person"
 * @endcode
 */
class Person : public DefaultObject {
public:

   /**
    * @brief Creates an empty person: empty id and name, age 0, ACTIVE.
    *
    * @par Usage
    * @code
    * Person person;
    * person.getAge();   // 0
    * @endcode
    */
   Person();

   /**
    * @brief Creates a person with the given identity and age.
    * @param id Stable record id.
    * @param fullName Human-readable name.
    * @param age Age in years.
    *
    * @par Usage
    * @code
    * Person person("u-001"_s, "Ada Lovelace"_s, 36_si);
    * person.getFullName();   // "Ada Lovelace"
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
    * @brief Returns the alternate display names.
    * @return The aliases; empty when none were set.
    */
   Array<String> getAliases() const;

   /**
    * @brief Replaces the alternate display names.
    * @param value New aliases.
    */
   void setAliases(const Array<String>& value);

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
    * @return The age; 0 for a default-constructed person.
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
    * @brief Returns a display label of the form `name (#id)`.
    * @return The label, for example `"Ada Lovelace (#u-001)"`.
    */
   String describe() const;

   /**
    * @brief Adds years to the current age.
    * @param years Number of years to add.
    *
    * @par Usage
    * @code
    * Person person("u-001"_s, "Ada Lovelace"_s, 36_si);
    * person.addYears(2_si);
    * person.getAge();   // 38
    * @endcode
    */
   void addYears(sint years);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::lang::reflection

#endif // COM_EXAMPLE_LANG_REFLECTION_PERSON_HPP
