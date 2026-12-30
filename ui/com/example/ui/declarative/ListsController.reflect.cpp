// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ListsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the lists page's controller.
 */

#include "com/example/ui/declarative/ListsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::ListsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(contactsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(chosenProperty,
      SA_UiBindable()
   ),
   SR_METHOD(viewProperty,
      SA_UiBindable()
   ),
   SR_METHOD(partsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(familyProperty,
      SA_UiBindable()
   ),
   SR_METHOD(call,
      SA_UiHandler()
   ),
   SR_METHOD(choose,
      SA_UiHandler()
   ),
   SR_METHOD(chooseParts,
      SA_UiHandler()
   ),
   SR_METHOD(add,
      SA_UiHandler()
   ),
   SR_METHOD(remove,
      SA_UiHandler()
   ),
   SR_METHOD(rename,
      SA_UiHandler()
   ),
   SR_METHOD(moveCity,
      SA_UiHandler()
   ),
   SR_METHOD(fill,
      SA_UiHandler()
   )
);
