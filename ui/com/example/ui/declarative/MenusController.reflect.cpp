// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MenusController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the menus page's controller.
 */
#include "com/example/ui/declarative/MenusController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::MenusController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_PROPERTY(palette, setPalette,
      SA_UiInject(required)
   ),
   SR_PROPERTY(paletteButton, setPaletteButton,
      SA_UiInject(required)
   ),
   SR_PROPERTY(find, setFind,
      SA_UiInject(required)
   ),
   SR_METHOD(newDocument,
      SA_UiHandler()
   ),
   SR_METHOD(open,
      SA_UiHandler()
   ),
   SR_METHOD(save,
      SA_UiHandler()
   ),
   SR_METHOD(copy,
      SA_UiHandler()
   ),
   SR_METHOD(paste,
      SA_UiHandler()
   ),
   SR_METHOD(canSave,
      SA_UiHandler()
   ),
   SR_METHOD(toggleCanSave,
      SA_UiHandler()
   ),
   SR_METHOD(showPalette,
      SA_UiHandler()
   ),
   SR_METHOD(closeFind,
      SA_UiHandler()
   ),
   SR_METHOD(showFind,
      SA_UiHandler()
   )
);
