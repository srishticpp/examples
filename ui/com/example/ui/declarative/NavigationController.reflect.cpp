// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: NavigationController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection registration for the declarative playground's navigation pages' controller.
 */

#include "com/example/ui/declarative/NavigationController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// The bar's shared switches, the log, the matrix and acted come from PlaygroundBench.
SR_CLASS(::com::example::ui::declarative::NavigationController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(pageProperty,
      SA_UiBindable()
   ),
   SR_METHOD(dotProperty,
      SA_UiBindable()
   ),
   SR_METHOD(sectionProperty,
      SA_UiBindable()
   ),
   SR_METHOD(wideProperty,
      SA_UiBindable()
   ),
   SR_METHOD(tabProperty,
      SA_UiBindable()
   ),
   SR_METHOD(stepProperty,
      SA_UiBindable()
   ),
   SR_METHOD(changeValues,
      SA_UiHandler()
   )
);
