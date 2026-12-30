// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: FeedbackController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection registration for the declarative playground's feedback pages' controller.
 */

#include "com/example/ui/declarative/FeedbackController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// The bar's shared switches, the log, the matrix and acted come from PlaygroundBench.
SR_CLASS(::com::example::ui::declarative::FeedbackController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(progressProperty,
      SA_UiBindable()
   ),
   SR_METHOD(countProperty,
      SA_UiBindable()
   ),
   SR_METHOD(busyProperty,
      SA_UiBindable()
   ),
   SR_METHOD(changeValues,
      SA_UiHandler()
   ),
   SR_METHOD(showToasts,
      SA_UiHandler()
   )
);
