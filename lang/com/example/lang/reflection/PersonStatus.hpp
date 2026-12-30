/*
 * Reflection guide sample status enum.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_REFLECTION_PERSONSTATUS_HPP
#define COM_EXAMPLE_LANG_REFLECTION_PERSONSTATUS_HPP

namespace com::example::lang::reflection {

/**
 * @brief Lifecycle status of the reflection guide's sample Person.
 * @since SCPP1.0
 *
 * @details Registered with SR_ENUM in PersonStatus.reflect.cpp so the guide can show
 * how an enum property is read and written through reflection.
 */
enum class PersonStatus {
   /// The record is in use.
   ACTIVE,
   /// The record has been switched off; reflection names it "disabled".
   DISABLED
};
} // namespace com::example::lang::reflection

#endif // COM_EXAMPLE_LANG_REFLECTION_PERSONSTATUS_HPP
