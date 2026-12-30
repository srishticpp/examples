/*
 * XML mapper guide custom property converter declaration.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_XML_MAPPER_ACCESSCODECONVERTER_HPP
#define COM_EXAMPLE_XML_MAPPER_ACCESSCODECONVERTER_HPP

#include "com/srishticpp/lang/Any.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/reflect/TypeDescriptor.hpp"
#include "com/srishticpp/xml/XmlConverter.hpp"

namespace com::example::xml::mapper {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::xml::XmlConverter;
/// @endcond

/**
 * @brief Custom XML converter for the guide's employee access codes.
 * @since SCPP1.0
 *
 * @details Person.reflect.cpp attaches this converter to the `access-code`
 * element with SA_XmlSerialize and SA_XmlDeserialize, so the XML mapper writes
 * an access code with an `EMP-` prefix and strips that prefix when it reads
 * one back. The converter holds no state.
 *
 * @par Usage
 * @code
 * // Attached in Person.reflect.cpp; the mapper then calls it for access-code:
 * //    SA_XmlSerialize(AccessCodeConverter), SA_XmlDeserialize(AccessCodeConverter)
 * AccessCodeConverter converter;
 * // type: the declared property type the mapper passes in; it is not consulted
 * converter.toXml(Any::of("ADA"_s), type);              // "EMP-ADA"
 * converter.fromXml("EMP-ADA"_s, type).get<String>();   // "ADA"
 * @endcode
 */
class AccessCodeConverter : public DefaultObject, public XmlConverter {
public:

   /**
    * @brief Writes an access code as XML text.
    * @param value The access code, held as a String.
    * @param declaredType Declared type of the property; not consulted.
    * @return `EMP-` followed by the code, or an empty String for an empty code.
    *
    * @par Usage
    * @code
    * converter.toXml(Any::of("ADA"_s), type);   // "EMP-ADA"
    * converter.toXml(Any::of(String::EMPTY), type);   // ""
    * @endcode
    */
   String toXml(const Any& value,
                const reflect::TypeDescriptor& declaredType) const override;

   /**
    * @brief Reads an access code from XML text.
    * @param value The element text.
    * @param declaredType Declared type of the property; not consulted.
    * @return The text without its `EMP-` prefix, held as a String; text without
    *         the prefix is returned unchanged.
    *
    * @par Usage
    * @code
    * converter.fromXml("EMP-ADA"_s, type).get<String>();   // "ADA"
    * converter.fromXml("ADA"_s, type).get<String>();       // "ADA"
    * @endcode
    */
   Any fromXml(const String& value,
               const reflect::TypeDescriptor& declaredType) const override;
};
} // namespace com::example::xml::mapper

#endif // COM_EXAMPLE_XML_MAPPER_ACCESSCODECONVERTER_HPP
