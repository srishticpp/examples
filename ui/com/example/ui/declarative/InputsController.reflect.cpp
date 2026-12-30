// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: InputsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Registers the inputs page's controller for reflection and markup.
 */

#include "com/example/ui/declarative/InputsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// SA_UiBindable for a `${name}` source, SA_UiInject for an `s:id` the controller is given, and SA_UiHandler for
// `#name`, which an event attribute names.
SR_CLASS(::com::example::ui::declarative::InputsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(machinesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(levelProperty,
      SA_UiBindable()
   ),
   SR_METHOD(lowProperty,
      SA_UiBindable()
   ),
   SR_METHOD(highProperty,
      SA_UiBindable()
   ),
   SR_METHOD(starsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(shortcutProperty,
      SA_UiBindable()
   ),
   SR_METHOD(accentProperty,
      SA_UiBindable()
   ),
   SR_METHOD(nameProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(matrix, setMatrix,
      SA_UiInject(required)
   ),
   SR_PROPERTY(log, setLog,
      SA_UiInject(required)
   ),
   SR_METHOD(valueChanged,
      SA_UiHandler()
   ),
   SR_METHOD(acted,
      SA_UiHandler()
   ),
   SR_METHOD(changeValues,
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
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
