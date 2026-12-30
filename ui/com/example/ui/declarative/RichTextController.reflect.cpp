// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: RichTextController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Registers the rich text page's controller for markup.
 */
#include "com/example/ui/declarative/RichTextController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::RichTextController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(notesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(editableProperty,
      SA_UiBindable()
   ),
   SR_METHOD(selectionMoved,
      SA_UiHandler()
   ),
   SR_METHOD(openLink,
      SA_UiHandler()
   ),
   SR_METHOD(resolveImage,
      SA_UiHandler()
   ),
   SR_METHOD(toggleEditable,
      SA_UiHandler()
   ),
   SR_METHOD(replaceNotes,
      SA_UiHandler()
   )
);
