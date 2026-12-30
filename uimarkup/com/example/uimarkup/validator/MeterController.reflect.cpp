// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: MeterController's reflection: the injection point and the handler a document may name.

#include "com/example/uimarkup/validator/MeterController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::uimarkup::validator::MeterController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::srishticpp::lang::DefaultObject),
   SR_CONSTRUCTOR(),
   SR_PROPERTY(meter, setMeter,
      SA_UiInject(required)
   ),
   SR_METHOD(raise,
      SA_UiHandler()
   )
);
