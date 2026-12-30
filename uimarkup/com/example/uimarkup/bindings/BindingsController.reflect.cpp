// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: BindingsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the bindings playground's controller and model.
 */

#include "com/example/uimarkup/bindings/BindingsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// A binding source is approved with SA_UiBindable: `${name}` finds the reflected `nameProperty()` by its name,
// and reflection alone never makes a member reachable from a document.
SR_CLASS(::com::example::uimarkup::bindings::BindingsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(nameProperty,
      SA_UiBindable()
   ),
   SR_METHOD(volumeProperty,
      SA_UiBindable()
   ),
   SR_METHOD(canSaveProperty,
      SA_UiBindable()
   ),
   SR_METHOD(showDetailsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(statusProperty,
      SA_UiBindable()
   ),
   SR_METHOD(customerProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(log, setLog,
      SA_UiInject(required)
   ),
   SR_PROPERTY(greeting, setGreeting,
      SA_UiInject(required)
   ),
   SR_PROPERTY(nameLabel, setNameLabel,
      SA_UiInject(required)
   ),
   SR_METHOD(save,
      SA_UiHandler()
   ),
   SR_METHOD(nameFromCode,
      SA_UiHandler()
   ),
   SR_METHOD(volumeFromCode,
      SA_UiHandler()
   ),
   SR_METHOD(chooseFirstCustomer,
      SA_UiHandler()
   ),
   SR_METHOD(chooseSecondCustomer,
      SA_UiHandler()
   ),
   SR_METHOD(chooseNoCustomer,
      SA_UiHandler()
   ),
   SR_METHOD(writeBoundLabel,
      SA_UiHandler()
   ),
   SR_METHOD(takeOutNameLabel,
      SA_UiHandler()
   ),
   SR_METHOD(putBackNameLabel,
      SA_UiHandler()
   ),
   SR_METHOD(reset,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
