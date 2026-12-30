// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: TasksController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the Tasks application's controller: what its documents may bind to and call.
 */

#include "com/example/uimarkup/mobile/TasksController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// Reflection describes; the annotations approve. A document reaches a property only through SA_UiBindable and a
// method only through SA_UiHandler, so nothing else the controller declares is reachable from markup.
SR_CLASS(::com::example::uimarkup::mobile::TasksController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(tasksProperty,
      SA_UiBindable()
   ),
   SR_METHOD(summaryProperty,
      SA_UiBindable()
   ),
   SR_METHOD(hasTasksProperty,
      SA_UiBindable()
   ),
   SR_METHOD(emptyProperty,
      SA_UiBindable()
   ),
   SR_METHOD(pageTitleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(canGoBackProperty,
      SA_UiBindable()
   ),
   SR_METHOD(showsNavigationProperty,
      SA_UiBindable()
   ),
   SR_METHOD(headerShownProperty,
      SA_UiBindable()
   ),
   SR_METHOD(onTasksProperty,
      SA_UiBindable()
   ),
   SR_METHOD(onDetailProperty,
      SA_UiBindable()
   ),
   SR_METHOD(onSettingsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(draftTitleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(draftNotesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(draftDoneProperty,
      SA_UiBindable()
   ),
   SR_METHOD(titleErrorProperty,
      SA_UiBindable()
   ),
   SR_METHOD(titleInvalidProperty,
      SA_UiBindable()
   ),
   SR_METHOD(notesCountProperty,
      SA_UiBindable()
   ),
   SR_METHOD(notesInvalidProperty,
      SA_UiBindable()
   ),
   SR_METHOD(notesWithinProperty,
      SA_UiBindable()
   ),
   SR_METHOD(canSaveProperty,
      SA_UiBindable()
   ),
   SR_METHOD(editingProperty,
      SA_UiBindable()
   ),
   SR_METHOD(languageProperty,
      SA_UiBindable()
   ),
   SR_METHOD(darkAppearanceProperty,
      SA_UiBindable()
   ),
   SR_METHOD(safeAreaTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(keyboardTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(orientationTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(showTasks,
      SA_UiHandler()
   ),
   SR_METHOD(showSettings,
      SA_UiHandler()
   ),
   SR_METHOD(addTask,
      SA_UiHandler()
   ),
   SR_METHOD(openChosen,
      SA_UiHandler()
   ),
   SR_METHOD(activateChosen,
      SA_UiHandler()
   ),
   SR_METHOD(back,
      SA_UiHandler()
   ),
   SR_METHOD(save,
      SA_UiHandler()
   ),
   SR_METHOD(deleteTask,
      SA_UiHandler()
   ),
   SR_METHOD(reset,
      SA_UiHandler()
   ),
   SR_METHOD(insetsChanged,
      SA_UiHandler()
   ),
   SR_METHOD(resized,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
