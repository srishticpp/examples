// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundBench.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection registration for the declarative playground's shared page controller.
 */

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// No constructor: a bench is made only as part of a page's controller, which names it with SR_BASE and inherits
// these injection points, handlers and the initializer.
SR_CLASS(::com::example::ui::declarative::PlaygroundBench,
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
   SR_METHOD(toggleReducedMotion,
      SA_UiHandler()
   ),
   SR_METHOD(reset,
      SA_UiHandler()
   ),
   SR_METHOD(closing,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
