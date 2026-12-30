// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DialogsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the windows page's dialog documents' controller.
 */
#include "com/example/ui/declarative/DialogsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::DialogsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(answered,
      SA_UiHandler()
   ),
   SR_METHOD(inputAnswered,
      SA_UiHandler()
   ),
   SR_METHOD(colorAnswered,
      SA_UiHandler()
   ),
   SR_METHOD(fontAnswered,
      SA_UiHandler()
   ),
   SR_METHOD(pageTurned,
      SA_UiHandler()
   ),
   SR_METHOD(acted,
      SA_UiHandler()
   )
);
