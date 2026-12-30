// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ButtonFamilyController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection for the button-family page's controller: its binding source, injection points, handlers,
 *              the copy button's callback and the initializer.
 */

#include "com/example/ui/declarative/ButtonFamilyController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// A document reaches a controller member only through these annotations: SA_UiBindable for `${wifi}`, SA_UiInject
// for an `s:id` the controller is given, and SA_UiHandler for `#name`, which an event attribute or a callback names.
SR_CLASS(::com::example::ui::declarative::ButtonFamilyController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(wifiProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(matrix, setMatrix,
      SA_UiInject(required)
   ),
   SR_PROPERTY(log, setLog,
      SA_UiInject(required)
   ),
   SR_METHOD(acted,
      SA_UiHandler()
   ),
   SR_METHOD(followed,
      SA_UiHandler()
   ),
   SR_METHOD(currentKey,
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
   SR_METHOD(flipWifi,
      SA_UiHandler()
   ),
   SR_METHOD(reset,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
