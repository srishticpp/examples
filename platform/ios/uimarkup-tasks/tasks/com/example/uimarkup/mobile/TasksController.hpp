// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: TasksController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the Tasks mobile application: its navigation, its tasks, the draft the detail page
 *              edits and validates, and the settings.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_MOBILE_TASKSCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_MOBILE_TASKSCONTROLLER_HPP

#include "com/example/uimarkup/mobile/Task.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/ListModel.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::mobile {
/// @cond INTERNAL
using com::srishticpp::ui::control::ListModel;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The Tasks application's logic. The documents declare what shows; this decides what it says. Every property is one a
 * document binds to by name (`${pageTitle}` finds `pageTitleProperty()`), every handler one it names (`#save`), and
 * every string it makes comes from the application's translations, made again when the language changes.
 *
 * Navigation is a stack of one level under two sections: Tasks and Settings are the sections the bottom bar
 * switches between, and a task's detail page is pushed over Tasks -- the bar hides, Back shows -- and popped by Back,
 * by Save or Delete, or by the system's Back (Android's Back button arrives as the window's close request, which
 * this answers by popping instead of closing).
 *
 * The detail page edits a draft, not the task: the fields are bound both ways to `draftTitle`, `draftNotes` and
 * `draftDone`, the draft is validated as it changes, and Save -- enabled only while the draft is valid -- copies it
 * into the task, whose row follows.
 */
class TasksController : public DefaultObject {
public:
   /// The longest title, in characters.
   static const sint TITLE_LIMIT;

   /// The longest notes, in characters.
   static const sint NOTES_LIMIT;

   /// The least height, in points, the keyboard must leave for the header to keep its place over the page.
   static const sdouble HEADER_ROOM;

   TasksController();

   /// Whether the header fits a window @p windowHeight points tall with @p keyboardHeight of it under the keyboard:
   /// in landscape a phone's keyboard leaves room for little more than the header, and the field being typed in
   /// comes first.
   static sbool headerFits(sdouble windowHeight, sdouble keyboardHeight);

   /// The tasks the list shows.
   Property<SafePointer<ListModel<Task> > > tasksProperty();

   /// "3 tasks, 1 done", in the language in force.
   Property<String> summaryProperty();

   /// Whether there is any task: the list shows while there is, the empty state while there is not.
   Property<sbool> hasTasksProperty();

   /// The opposite of hasTasks.
   Property<sbool> emptyProperty();

   /// The header's title: the current page's.
   Property<String> pageTitleProperty();

   /// Whether a page is pushed, so Back shows.
   Property<sbool> canGoBackProperty();

   /// Whether the bottom navigation shows: not while a page is pushed.
   Property<sbool> showsNavigationProperty();

   /// Whether the header shows: not while the keyboard leaves too little room for it and the page (headerFits()).
   Property<sbool> headerShownProperty();

   /// Which page shows: exactly one of these three is true.
   Property<sbool> onTasksProperty();
   Property<sbool> onDetailProperty();
   Property<sbool> onSettingsProperty();

   /// The draft the detail page edits.
   Property<String> draftTitleProperty();
   Property<String> draftNotesProperty();
   Property<sbool> draftDoneProperty();

   /// What is wrong with the title, once it has been edited; empty while nothing is.
   Property<String> titleErrorProperty();

   /// Whether titleError says something.
   Property<sbool> titleInvalidProperty();

   /// How much of the notes' limit is used, or that it is passed.
   Property<String> notesCountProperty();

   /// Whether the notes pass their limit: notesCount() is then an error, shown as the title's error is.
   Property<sbool> notesInvalidProperty();

   /// Whether the notes are within their limit: notesCount() is then a count.
   Property<sbool> notesWithinProperty();

   /// Whether the draft may be saved.
   Property<sbool> canSaveProperty();

   /// Whether the detail page edits a task that exists, so Delete shows; false for a new one.
   Property<sbool> editingProperty();

   /// The language chosen: 0 English, 1 Arabic.
   Property<sint> languageProperty();

   /// Whether the dark appearance is chosen.
   Property<sbool> darkAppearanceProperty();

   /// What the window reports of the safe area, the keyboard and its shape.
   Property<String> safeAreaTextProperty();
   Property<String> keyboardTextProperty();
   Property<String> orientationTextProperty();

   /// The bottom bar's Tasks: shows the list.
   void showTasks();

   /// The bottom bar's Settings: shows the settings.
   void showSettings();

   /// New task: pushes the detail page over an empty draft.
   void addTask();

   /**
    * The list's selection made with a finger or the pointer: pushes the detail page over the chosen task's draft. A
    * selection the keys made opens nothing -- the arrows move through the list -- and Enter opens it (activateChosen).
    */
   void openChosen();

   /// The list's activation -- Enter, or a double click: pushes the detail page over the chosen or current task.
   void activateChosen();

   /// Back: pops the detail page, dropping the draft. Does nothing when no page is pushed.
   void back();

   /// Save: copies the draft into its task, adding it if it is new, and pops. Does nothing while the draft is invalid.
   void save();

   /// Delete: removes the task being edited, and pops.
   void deleteTask();

   /// Restores the sample tasks.
   void reset();

   /// The window's safe area or keyboard changed.
   void insetsChanged();

   /// The window changed size, as a rotation does.
   void resized();

   /// The initializer: holds the window and the list, answers the window's close request, and reads its insets.
   void initialize(const LoadedUi& loaded);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::mobile

#endif // COM_EXAMPLE_UIMARKUP_MOBILE_TASKSCONTROLLER_HPP
