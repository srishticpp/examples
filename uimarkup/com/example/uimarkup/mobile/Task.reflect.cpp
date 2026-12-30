// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Task.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the Tasks application's rows: what the list's item template may bind to.
 */

#include "com/example/uimarkup/mobile/Task.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// `${item.title}` in the item template finds titleProperty() by its name; SA_UiBindable is what makes it reachable.
SR_CLASS(::com::example::uimarkup::mobile::Task,
   SR_METHOD(titleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(notesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(doneProperty,
      SA_UiBindable()
   )
);
