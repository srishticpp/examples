// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: WindowsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the windows page's controller.
 */
#include "com/example/ui/declarative/WindowsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::WindowsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_PROPERTY(confirm, setConfirm,
      SA_UiInject(required)
   ),
   SR_PROPERTY(help, setHelp,
      SA_UiInject(required)
   ),
   SR_PROPERTY(popoverButton, setPopoverButton,
      SA_UiInject(required)
   ),
   SR_METHOD(showMessage,
      SA_UiHandler()
   ),
   SR_METHOD(showInput,
      SA_UiHandler()
   ),
   SR_METHOD(showDialog,
      SA_UiHandler()
   ),
   SR_METHOD(showWizard,
      SA_UiHandler()
   ),
   SR_METHOD(showColor,
      SA_UiHandler()
   ),
   SR_METHOD(showFont,
      SA_UiHandler()
   ),
   SR_METHOD(showWindow,
      SA_UiHandler()
   ),
   SR_METHOD(showProgress,
      SA_UiHandler()
   ),
   SR_METHOD(showToast,
      SA_UiHandler()
   ),
   SR_METHOD(showDefined,
      SA_UiHandler()
   ),
   SR_METHOD(showPopover,
      SA_UiHandler()
   ),
   SR_METHOD(answered,
      SA_UiHandler()
   ),
   SR_METHOD(popoverHidden,
      SA_UiHandler()
   ),
   SR_METHOD(activated,
      SA_UiHandler()
   )
);
