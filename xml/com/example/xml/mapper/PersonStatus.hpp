/*
 * XML mapper guide person status enum.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_XML_MAPPER_PERSONSTATUS_HPP
#define COM_EXAMPLE_XML_MAPPER_PERSONSTATUS_HPP

namespace com::example::xml::mapper {

/**
 * @brief Lifecycle status of the XML mapper guide's sample Person.
 * @since SCPP1.0
 *
 * @details Registered in PersonStatus.reflect.cpp so the mapper writes and
 * reads the `status` element by constant name, defaulting to ACTIVE.
 */
enum class PersonStatus {
   /// The account is in use.
   ACTIVE,
   /// The account has been switched off.
   DISABLED
};
} // namespace com::example::xml::mapper

#endif // COM_EXAMPLE_XML_MAPPER_PERSONSTATUS_HPP
