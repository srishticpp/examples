// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: GreeterController's reflection: the injection points and the handler a document may name.

#include "com/example/uimarkup/hello/GreeterController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::uimarkup::hello::GreeterController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::srishticpp::lang::DefaultObject),
   SR_CONSTRUCTOR(),
   SR_PROPERTY(greeting, setGreeting,
      SA_UiInject(required)
   ),
   SR_PROPERTY(nameField, setNameField,
      SA_UiInject(required)
   ),
   SR_METHOD(greet,
      SA_UiHandler()
   )
);
