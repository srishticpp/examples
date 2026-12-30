// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: SlotsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the slots and images page's controller.
 */

#include "com/example/ui/declarative/SlotsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::SlotsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(imageClicked,
      SA_UiHandler()
   )
);
