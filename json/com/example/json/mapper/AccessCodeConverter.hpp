/*
 * JSON mapper guide custom property converter declaration.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_JSON_MAPPER_ACCESSCODECONVERTER_HPP
#define COM_EXAMPLE_JSON_MAPPER_ACCESSCODECONVERTER_HPP

#include "com/srishticpp/json/JsonConverter.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/lang/Any.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/reflect/TypeDescriptor.hpp"

namespace com::example::json::mapper {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using namespace com::srishticpp::json;
/// @endcond

/**
 * @brief JSON converter that adds and strips the "EMP-" prefix of an access code.
 *
 * Person.reflect.cpp attaches it to the access_code property. Writing, a code
 * such as 1234 becomes "EMP-1234" and an empty code becomes JSON null; reading,
 * a leading "EMP-" is removed and any other text is kept as it is. The
 * converter holds no state and is safe to share between threads.
 *
 * @par Usage
 * @code
 * Person person("u-001"_s, "Ada Lovelace"_s, 36_si);
 * person.setAccessCode("1234"_s);
 * JsonMapper::toJson(person);   // ... "access_code":"EMP-1234" ...
 * @endcode
 *
 * @since SCPP1.0
 */
class AccessCodeConverter : public DefaultObject, public JsonConverter {
public:

   /**
    * @brief Writes an access code with the "EMP-" prefix.
    *
    * @param value the access code, holding a String
    * @param declaredType the declared property type; unused
    * @return the prefixed code, or JSON null when the code is empty
    *
    * @par Usage
    * @code
    * Person person("u-001"_s, "Ada Lovelace"_s, 36_si);
    * person.setAccessCode("ADA"_s);
    * JsonMapper::toJson(person);   // ... "access_code":"EMP-ADA" ...
    * @endcode
    */
   JsonElement toJson(const Any& value,
                      const reflect::TypeDescriptor& declaredType) const override;

   /**
    * @brief Reads an access code, removing a leading "EMP-" prefix.
    *
    * @param value the JSON string to read
    * @param declaredType the declared property type; unused
    * @return the code without its prefix, as a String
    *
    * @par Usage
    * @code
    * Person person = JsonMapper::fromJson<Person>(
    *    R"({"full_name":"Ada Lovelace","access_code":"EMP-ADA"})"_s);
    * person.getAccessCode();   // "ADA"
    * @endcode
    */
   Any fromJson(const JsonElement& value,
                const reflect::TypeDescriptor& declaredType) const override;
};
} // namespace com::example::json::mapper

#endif // COM_EXAMPLE_JSON_MAPPER_ACCESSCODECONVERTER_HPP
