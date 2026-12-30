// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Contact.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the lists page's rows: what a row template may bind to.
 */

#include "com/example/ui/declarative/Contact.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::Contact,
   SR_METHOD(nameProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(city, setCity,
      SA_UiBindable()
   )
);
