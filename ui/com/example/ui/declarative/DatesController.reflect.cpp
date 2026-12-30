// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DatesController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection registration for the declarative playground's dates page controller.
 */

#include "com/example/ui/declarative/DatesController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// The bar's shared switches, the log and the matrix come from PlaygroundBench.
SR_CLASS(::com::example::ui::declarative::DatesController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(dueProperty,
      SA_UiBindable()
   ),
   SR_METHOD(periodProperty,
      SA_UiBindable()
   ),
   SR_METHOD(changeValues,
      SA_UiHandler()
   )
);
