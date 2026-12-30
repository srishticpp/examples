// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DocumentsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Registers the documents page's controller for markup.
 */
#include "com/example/ui/declarative/DocumentsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::DocumentsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(codeProperty,
      SA_UiBindable()
   ),
   SR_METHOD(draftProperty,
      SA_UiBindable()
   ),
   SR_METHOD(addressProperty,
      SA_UiBindable()
   ),
   SR_METHOD(zoomProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(trace, setTrace,
      SA_UiInject(required)
   ),
   SR_PROPERTY(wideScroll, setWideScroll,
      SA_UiInject(required)
   ),
   SR_METHOD(loadPage,
      SA_UiHandler()
   ),
   SR_METHOD(followLink,
      SA_UiHandler()
   ),
   SR_METHOD(navigated,
      SA_UiHandler()
   ),
   SR_METHOD(browserChanged,
      SA_UiHandler()
   ),
   SR_METHOD(appendLine,
      SA_UiHandler()
   ),
   SR_METHOD(secondPage,
      SA_UiHandler()
   )
);
