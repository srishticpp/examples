// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LayoutsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the layouts page controller: what its document may inject and call.
 */

#include "com/example/ui/declarative/LayoutsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// A document reaches a controller member only through these annotations: SA_UiInject for an `s:id` the controller
// is given, and SA_UiHandler for `#name`, which an event attribute names.
SR_CLASS(::com::example::ui::declarative::LayoutsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_PROPERTY(layouts, setLayouts,
      SA_UiInject(required)
   ),
   SR_PROPERTY(wrap, setWrap,
      SA_UiInject(required)
   ),
   SR_PROPERTY(log, setLog,
      SA_UiInject(required)
   ),
   SR_METHOD(acted,
      SA_UiHandler()
   ),
   SR_METHOD(addChip,
      SA_UiHandler()
   ),
   SR_METHOD(toggleDirection,
      SA_UiHandler()
   ),
   SR_METHOD(nextTheme,
      SA_UiHandler()
   ),
   SR_METHOD(toggleStyleSheet,
      SA_UiHandler()
   ),
   SR_METHOD(toggleEnabled,
      SA_UiHandler()
   ),
   SR_METHOD(reset,
      SA_UiHandler()
   ),
   SR_METHOD(splitChanged,
      SA_UiHandler()
   ),
   SR_METHOD(closing,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
