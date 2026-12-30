// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Customer.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the bindings playground's model.
 */

#include "com/example/uimarkup/bindings/Customer.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// A binding source is approved with SA_UiBindable: `${name}` finds the reflected `nameProperty()` by its name,
// and reflection alone never makes a member reachable from a document.
SR_CLASS(::com::example::uimarkup::bindings::Customer,
   SR_METHOD(nameProperty,
      SA_UiBindable()
   )
);
