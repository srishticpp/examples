// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DataController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Runtime reflection for the data views page's controller.
 */
#include "com/example/ui/declarative/DataController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::DataController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(ordersProperty,
      SA_UiBindable()
   ),
   SR_METHOD(foldersProperty,
      SA_UiBindable()
   ),
   SR_METHOD(historyProperty,
      SA_UiBindable()
   ),
   SR_METHOD(open,
      SA_UiHandler()
   ),
   SR_METHOD(share,
      SA_UiHandler()
   ),
   SR_METHOD(sizeOf,
      SA_UiHandler()
   ),
   SR_METHOD(chosen,
      SA_UiHandler()
   ),
   SR_METHOD(choose,
      SA_UiHandler()
   ),
   SR_METHOD(advance,
      SA_UiHandler()
   ),
   SR_METHOD(fill,
      SA_UiHandler()
   ),
   SR_METHOD(addFolder,
      SA_UiHandler()
   ),
   SR_METHOD(edit,
      SA_UiHandler()
   )
);
