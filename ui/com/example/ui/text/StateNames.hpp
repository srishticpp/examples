// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the reader-facing name of a ValidationState, for
// InputValidationDemo's status line.
#pragma once

#ifndef COM_EXAMPLE_UI_TEXT_STATENAMES_HPP
#define COM_EXAMPLE_UI_TEXT_STATENAMES_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/ValidationState.hpp"

namespace com::example::ui::text {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/** @brief The name of a state, for the status line. */
class StateNames final {
public:
   StateNames() = delete;

   /** @brief A short phrase saying what @p state means to the reader. */
   static String of(ValidationState state);
};
} // namespace com::example::ui::text

#endif // COM_EXAMPLE_UI_TEXT_STATENAMES_HPP
