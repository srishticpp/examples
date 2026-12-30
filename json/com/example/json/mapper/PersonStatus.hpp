/*
 * JSON mapper guide person status enum.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_JSON_MAPPER_PERSONSTATUS_HPP
#define COM_EXAMPLE_JSON_MAPPER_PERSONSTATUS_HPP

namespace com::example::json::mapper {

/**
 * @brief The account status of a Person.
 *
 * PersonStatus.reflect.cpp registers the constants so JsonMapper writes and
 * reads them by name.
 *
 * @par Usage
 * @code
 * Person person;
 * person.setStatus(PersonStatus::DISABLED);
 * person.getStatus() == PersonStatus::DISABLED;   // true; JSON "status":"DISABLED"
 * @endcode
 *
 * @since SCPP1.0
 */
enum class PersonStatus {
   /// The account is in use.
   ACTIVE,
   /// The account has been switched off.
   DISABLED
};
} // namespace com::example::json::mapper

#endif // COM_EXAMPLE_JSON_MAPPER_PERSONSTATUS_HPP
