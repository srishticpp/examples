// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Customer.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of a customer: what a row's cell templates may bind to.
 */

#include "com/example/uimarkup/customers/Customer.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// A cell template reaches the row's customer as `item`; each step it takes needs SA_UiBindable.
SR_CLASS(::com::example::uimarkup::customers::Customer,
   SR_METHOD(nameProperty,
      SA_UiBindable()
   ),
   SR_METHOD(emailProperty,
      SA_UiBindable()
   ),
   SR_METHOD(cityProperty,
      SA_UiBindable()
   ),
   SR_METHOD(activeProperty,
      SA_UiBindable()
   )
);
