// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: the Getting Started controller, which answers the greeting window's button.
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_HELLO_GREETERCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_HELLO_GREETERCONTROLLER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"

namespace com::example::uimarkup::hello {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::TextField;
/// @endcond

/// Answers the greeting window: the loader injects its label and field and calls greet() on each press.
class GreeterController : public DefaultObject {
public:
   GreeterController();

   /// Injection point `greeting`.
   SafePointer<Label> greeting() const;

   /// Sets injection point `greeting`.
   void setGreeting(SafePointer<Label> greeting);

   /// Injection point `nameField`.
   SafePointer<TextField> nameField() const;

   /// Sets injection point `nameField`.
   void setNameField(SafePointer<TextField> nameField);

   /// Handler of the button: greets whoever the field names.
   void greet();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::hello

#endif // COM_EXAMPLE_UIMARKUP_HELLO_GREETERCONTROLLER_HPP
