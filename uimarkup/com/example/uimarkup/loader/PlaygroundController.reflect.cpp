// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: What a markup document may reach of PlaygroundController: only what is annotated.
 */

#include "com/example/uimarkup/loader/PlaygroundController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::uimarkup::loader::PlaygroundController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_PROPERTY(log, setLog,
      SA_UiInject(required)
   ),
   SR_PROPERTY(optional, setOptional,
      SA_UiInject(required)
   ),
   SR_METHOD(save,
      SA_UiHandler()
   ),
   SR_METHOD(cancelled,
      SA_UiHandler()
   ),
   SR_METHOD(optionalPressed,
      SA_UiHandler()
   ),
   SR_METHOD(fireOptional,
      SA_UiHandler()
   ),
   SR_METHOD(pressOptionalAccessibly,
      SA_UiHandler()
   ),
   SR_METHOD(toggle,
      SA_UiHandler()
   ),
   SR_METHOD(areaPressed,
      SA_UiHandler()
   ),
   SR_METHOD(reset,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
