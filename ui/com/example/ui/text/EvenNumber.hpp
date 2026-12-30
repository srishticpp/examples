// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a validation rule written as two functions -- InputValidationDemo
// hands them to a FunctionValidator.
#pragma once

#ifndef COM_EXAMPLE_UI_TEXT_EVENNUMBER_HPP
#define COM_EXAMPLE_UI_TEXT_EVENNUMBER_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/ValidationState.hpp"

namespace com::example::ui::text {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/** @brief The rules written as functions: an even number, finished by rounding up. */
class EvenNumber final {
public:
   EvenNumber() = delete;

   /** @brief Digits only; empty or odd is on the way to a value, anything else never will be. */
   static ValidationState judge(String text);

   /** @brief What Enter makes of an intermediate text: the next even number up. */
   static String finish(String text);
};
} // namespace com::example::ui::text

#endif // COM_EXAMPLE_UI_TEXT_EVENNUMBER_HPP
