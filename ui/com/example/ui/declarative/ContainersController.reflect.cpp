// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ContainersController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection registration for the declarative playground's containers pages controller.
 */

#include "com/example/ui/declarative/ContainersController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// The bar's shared switches, the log and the matrix come from PlaygroundBench.
SR_CLASS(::com::example::ui::declarative::ContainersController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(layoutProperty,
      SA_UiBindable()
   ),
   SR_METHOD(panelOpenProperty,
      SA_UiBindable()
   ),
   SR_METHOD(sectionProperty,
      SA_UiBindable()
   ),
   SR_METHOD(useProxyProperty,
      SA_UiBindable()
   ),
   SR_METHOD(drawerOpenProperty,
      SA_UiBindable()
   ),
   SR_METHOD(panelTitleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(groupTitleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(cardTitleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(changeValues,
      SA_UiHandler()
   )
);
