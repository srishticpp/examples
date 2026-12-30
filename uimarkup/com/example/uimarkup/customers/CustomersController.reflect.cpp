// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomersController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the customer management window's controller: what its document may bind, inject and call.
 */

#include "com/example/uimarkup/customers/CustomersController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// Each member a document names is approved here. The can... handlers answer a command's canExecute callback; the
// directory, the history and the chosen customer are for C++ alone and are not reflected.
SR_CLASS(::com::example::uimarkup::customers::CustomersController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(customersProperty,
      SA_UiBindable()
   ),
   SR_METHOD(queryProperty,
      SA_UiBindable()
   ),
   SR_METHOD(inEnglishProperty,
      SA_UiBindable()
   ),
   SR_METHOD(inSpanishProperty,
      SA_UiBindable()
   ),
   SR_METHOD(inArabicProperty,
      SA_UiBindable()
   ),
   SR_METHOD(countTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(statusProperty,
      SA_UiBindable()
   ),
   SR_METHOD(listShownProperty,
      SA_UiBindable()
   ),
   SR_METHOD(detailShownProperty,
      SA_UiBindable()
   ),
   SR_METHOD(nothingFoundProperty,
      SA_UiBindable()
   ),
   SR_METHOD(somethingFoundProperty,
      SA_UiBindable()
   ),
   SR_METHOD(chosenProperty,
      SA_UiBindable()
   ),
   SR_METHOD(detailTitleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(editNameProperty,
      SA_UiBindable()
   ),
   SR_METHOD(editEmailProperty,
      SA_UiBindable()
   ),
   SR_METHOD(editCityProperty,
      SA_UiBindable()
   ),
   SR_METHOD(editActiveProperty,
      SA_UiBindable()
   ),
   SR_METHOD(nameErrorProperty,
      SA_UiBindable()
   ),
   SR_METHOD(emailErrorProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(table, setTable,
      SA_UiInject(required)
   ),
   SR_PROPERTY(searchField, setSearchField,
      SA_UiInject(required)
   ),
   SR_PROPERTY(toolBars, setToolBars,
      SA_UiInject(required)
   ),
   SR_PROPERTY(nameField, setNameField,
      SA_UiInject(required)
   ),
   SR_PROPERTY(emailField, setEmailField,
      SA_UiInject(required)
   ),
   SR_METHOD(newCustomer,
      SA_UiHandler()
   ),
   SR_METHOD(editChosen,
      SA_UiHandler()
   ),
   SR_METHOD(editCustomer,
      SA_UiHandler()
   ),
   SR_METHOD(deleteChosen,
      SA_UiHandler()
   ),
   SR_METHOD(save,
      SA_UiHandler()
   ),
   SR_METHOD(fieldLeft,
      SA_UiHandler()
   ),
   SR_METHOD(back,
      SA_UiHandler()
   ),
   SR_METHOD(undo,
      SA_UiHandler()
   ),
   SR_METHOD(redo,
      SA_UiHandler()
   ),
   SR_METHOD(chooseRow,
      SA_UiHandler()
   ),
   SR_METHOD(tableKeyPressed,
      SA_UiHandler()
   ),
   SR_METHOD(keyPressed,
      SA_UiHandler()
   ),
   SR_METHOD(toggleDirection,
      SA_UiHandler()
   ),
   SR_METHOD(useEnglish,
      SA_UiHandler()
   ),
   SR_METHOD(useSpanish,
      SA_UiHandler()
   ),
   SR_METHOD(useArabic,
      SA_UiHandler()
   ),
   SR_METHOD(canAdd,
      SA_UiHandler()
   ),
   SR_METHOD(canChange,
      SA_UiHandler()
   ),
   SR_METHOD(canUndo,
      SA_UiHandler()
   ),
   SR_METHOD(canRedo,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
