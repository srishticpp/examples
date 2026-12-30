// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: TasksController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the Tasks mobile application.
 */

#include "com/example/uimarkup/mobile/TasksController.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/FocusManager.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/DefaultListModel.hpp"
#include "com/srishticpp/ui/control/ListView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/event/ListenerRegistration.hpp"
#include "com/srishticpp/ui/geometry/Insets.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/graphics/Color.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeColorToken.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"
#include "com/srishticpp/ui/theme/ThemeMode.hpp"

namespace com::example::uimarkup::mobile {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::DefaultListModel;
using com::srishticpp::ui::control::ListView;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::event::ListenerRegistration;
using com::srishticpp::ui::geometry::Insets;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::graphics::Color;
using com::srishticpp::ui::theme::ThemeColorToken;
using com::srishticpp::ui::theme::ThemeManager;
using com::srishticpp::ui::theme::ThemeMode;

const sint    TasksController::TITLE_LIMIT = 60_si;
const sint    TasksController::NOTES_LIMIT = 200_si;
const sdouble TasksController::HEADER_ROOM = 240.0_sd;

struct TasksController::Data {
   /// The pages: the two sections and the page pushed over Tasks.
   static constexpr sint                    TASKS    = 0_si;
   static constexpr sint                    DETAIL   = 1_si;
   static constexpr sint                    SETTINGS = 2_si;

   SafePointer<DefaultListModel<Task> >     dModel = SafePointer<DefaultListModel<Task> >::create();
   Property<SafePointer<ListModel<Task> > > dTasks { SafePointer<ListModel<Task> >(null) };
   Property<String>                         dSummary { String::EMPTY };
   Property<sbool>                          dHasTasks { false };
   Property<sbool>                          dEmpty { true };
   Property<String>                         dPageTitle { String::EMPTY };
   Property<sbool>                          dCanGoBack { false };
   Property<sbool>                          dShowsNavigation { true };
   Property<sbool>                          dHeaderShown { true };
   Property<sbool>                          dOnTasks { true };
   Property<sbool>                          dOnDetail { false };
   Property<sbool>                          dOnSettings { false };
   Property<String>                         dDraftTitle { String::EMPTY };
   Property<String>                         dDraftNotes { String::EMPTY };
   Property<sbool>                          dDraftDone { false };
   Property<String>                         dTitleError { String::EMPTY };
   Property<sbool>                          dTitleInvalid { false };
   Property<String>                         dNotesCount { String::EMPTY };
   /// Whether the notes pass their limit: the count then reads as an error, styled as the title's is.
   Property<sbool>                          dNotesInvalid { false };
   Property<sbool>                          dNotesWithin { true };
   Property<sbool>                          dCanSave { false };
   Property<sbool>                          dEditing { false };
   Property<sint>                           dLanguage { 0_si };
   Property<sbool>                          dDarkAppearance { false };
   Property<String>                         dSafeAreaText { String::EMPTY };
   Property<String>                         dKeyboardText { String::EMPTY };
   Property<String>                         dOrientationText { String::EMPTY };
   sint                                     dPage { TASKS };
   /// The task the detail page edits; null-state for a new one.
   Task                                     dEdited { null };
   /// Whether the title has been edited since the page was pushed: a new task does not open on an error.
   sbool                                    dTitleTouched { false };
   /// Set while the controller fills the draft, so its own writes are not taken for the reader's.
   sbool                                    dFilling { false };
   WeakPointer<ListView<Task> >             dList;
   WeakPointer<TextField>                   dTitleField;
   /// Where the focus goes on each page when the one it stood on is put away: none of them raises a keyboard.
   WeakPointer<Component>                   dBack;
   WeakPointer<Component>                   dAdd;
   WeakPointer<Component>                   dLanguageControl;
   ListenerRegistration                     dLocaleListener { null };

   ~Data() {
      // The listener holds the data only weakly, but it stays registered until closed.
      if (!dLocaleListener.isNull()) {
         dLocaleListener.close();
      }
   }

   /// The sample tasks, in the language in force.
   void samples() {
      dModel->clear();
      dModel->add(Task(UiStrings::of("mobile.sample.groceries"_s), UiStrings::of("mobile.sample.groceriesNotes"_s),
                       false));
      dModel->add(Task(UiStrings::of("mobile.sample.call"_s), String::EMPTY, false));
      dModel->add(Task(UiStrings::of("mobile.sample.report"_s), String::EMPTY, true));
   }

   void summarize() {
      const sint count = dModel->size();
      sint       done  = 0_si;

      for (sint i = 0_si; i < count; ++i) {
         if (dModel->get(i).doneProperty().get()) {
            ++done;
         }
      }
      dSummary.set(UiStrings::plural("mobile.tasks.summary"_s, static_cast<slong>(count), done));
      dHasTasks.set(count > 0_si);
      dEmpty.set(count == 0_si);
   }

   void titlePage() {
      if (dPage == DETAIL) {
         dPageTitle.set(UiStrings::of(dEdited.isNull() ? "mobile.title.newTask"_s : "mobile.title.editTask"_s));
      } else {
         dPageTitle.set(UiStrings::of(dPage == SETTINGS ? "mobile.title.settings"_s : "mobile.title.tasks"_s));
      }
   }

   void showPage(sint page) {
      dPage = page;
      dOnTasks.set(page == TASKS);
      dOnDetail.set(page == DETAIL);
      dOnSettings.set(page == SETTINGS);
      dCanGoBack.set(page == DETAIL);
      dShowsNavigation.set(page != DETAIL);
      titlePage();
      settleFocus();
   }

   /// A page put away hides what it holds, and the focus does not move by itself: left on the list after a task was
   /// opened from it with the arrows, the keys went on choosing rows behind the detail page. Focus out of sight moves
   /// to the page now shown -- its Back, the list or Add, the language -- and focus still in sight stays where it is.
   void settleFocus() {
      SafePointer<Component> anchor;

      if (dPage == DETAIL) {
         anchor = dBack.lock();
      } else if (dPage == SETTINGS) {
         anchor = dLanguageControl.lock();
      } else if (dHasTasks.get()) {
         anchor = SafePointer<Component>(dList.lock());
      } else {
         anchor = dAdd.lock();   // the list hides with its last task
      }

      if (anchor.isNull()) {
         return;
      }
      Window window = windowOf(anchor);

      if (window.isNull()) {
         return;
      }
      const SafePointer<Component> focused = window.focusManager().focusedComponent();

      if (!focused.isNull() && !showing(focused)) {
         (void)window.focusManager().requestFocus(anchor);
      }
   }

   /// Whether the palette shown is dark, whoever chose it: read from its surface, so a dark high-contrast theme, whose
   /// name says nothing of dark, reads as dark too.
   static sbool darkShown() {
      const Color surface = ThemeManager::theme().color(ThemeColorToken::SURFACE);

      return(0.2126_sd * surface.red() + 0.7152_sd * surface.green() + 0.0722_sd * surface.blue() < 0.5_sd);
   }

   /// Whether @p component is in sight: visible, under visible containers.
   static sbool showing(SafePointer<Component> component) {
      for (SafePointer<Component> up = component; !up.isNull(); up = SafePointer<Component>(up->parent())) {
         if (!up->isVisible()) {
            return(false);
         }
      }
      return(true);
   }

   /// Judges the draft: the title's message, the notes' count, and whether Save is enabled.
   void validate() {
      const String title       = dDraftTitle.get().strip();
      const sint   titleLength = title.codePointCount();
      const sint   notesLength = dDraftNotes.get().codePointCount();
      String       titleError  = String::EMPTY;

      if (titleLength == 0_si) {
         titleError = UiStrings::of("mobile.error.titleRequired"_s);
      } else if (titleLength > TITLE_LIMIT) {
         titleError = UiStrings::of("mobile.error.titleTooLong"_s, TITLE_LIMIT);
      }
      const String shown = dTitleTouched ? titleError : String::EMPTY;

      dTitleError.set(shown);
      dTitleInvalid.set(!shown.isEmpty());
      dNotesCount.set(notesLength > NOTES_LIMIT ? UiStrings::of("mobile.error.notesTooLong"_s, NOTES_LIMIT) :
                      UiStrings::of("mobile.detail.notesCount"_s, notesLength, NOTES_LIMIT));
      dNotesInvalid.set(notesLength > NOTES_LIMIT);
      dNotesWithin.set(notesLength <= NOTES_LIMIT);
      dCanSave.set(titleError.isEmpty() && notesLength <= NOTES_LIMIT);
   }

   /// Pushes the detail page over a draft of @p task, or of a new task when it is null-state.
   void edit(const Task& task) {
      dEdited       = task;
      dTitleTouched = false;
      dFilling      = true;
      dDraftTitle.set(task.isNull() ? String::EMPTY : task.titleProperty().get());
      dDraftNotes.set(task.isNull() ? String::EMPTY : task.notesProperty().get());
      dDraftDone.set(task.isNull() ? false : task.doneProperty().get());
      dFilling = false;
      dEditing.set(!task.isNull());
      validate();
      showPage(DETAIL);
      const SafePointer<TextField> field = dTitleField.lock();

      if (!field.isNull() && task.isNull()) {
         // A new task is typed at once: the focus takes the keyboard up, and the window keeps the field above it.
         Window window = windowOf(SafePointer<Component>(field));

         if (!window.isNull()) {
            (void)window.focusManager().requestFocus(SafePointer<Component>(field));
         }
      }
   }

   /// Pops the detail page back to Tasks, and lets go of the row that opened it so a tap on it opens it again.
   void pop() {
      const sint opened = dEdited.isNull() ? -1_si : dModel->indexOf(dEdited);

      dEdited = Task(null);
      showPage(TASKS);
      SafePointer<ListView<Task> > list = dList.lock();

      if (!list.isNull()) {
         if (list->selectedIndex() >= 0_si) {
            list->clearSelection();
         }
         // A keyboard reader comes back to the row they opened, to go on from there. A list a finger came back to
         // holds no keyboard place, and a row tinted as current reads as one still chosen.
         list->setFocusedIndex(drivenByKeys(SafePointer<Component>(list)) ? opened : -1_si);
      }
   }

   /// Whether the reader's last input in @p component's window was a key: the window shows its focus then.
   static sbool drivenByKeys(const SafePointer<Component>& component) {
      Window window = windowOf(component);

      return(!window.isNull() && window.focusManager().isFocusVisible());
   }

   /// What the window reports now, written for the settings page.
   void readWindow() {
      const SafePointer<ListView<Task> > list = dList.lock();

      if (list.isNull()) {
         return;
      }
      Window window = windowOf(SafePointer<Component>(list));

      if (window.isNull()) {
         return;
      }
      const Insets    safe     = window.safeAreaInsets();
      const Insets    keyboard = window.keyboardInsets();
      const Rectangle bounds   = window.bounds();

      const sbool mirrored = Application::layoutDirection() == LayoutDirection::RIGHT_TO_LEFT;

      dSafeAreaText.set(UiStrings::of("mobile.settings.safeArea"_s, points(safe.top()), points(safe.bottom()),
                                      points(mirrored ? safe.right() : safe.left()),
                                      points(mirrored ? safe.left() : safe.right())));
      dKeyboardText.set(UiStrings::of("mobile.settings.keyboard"_s, points(keyboard.bottom())));
      dHeaderShown.set(headerFits(bounds.height(), keyboard.bottom()));
      dOrientationText.set(UiStrings::of(bounds.width() > bounds.height() ? "mobile.settings.landscape"_s :
                                         "mobile.settings.portrait"_s, points(bounds.width()),
                                         points(bounds.height())));
   }

   /// Everything the controller wrote in the language in force, written again in the new one.
   void retranslate() {
      summarize();
      titlePage();
      validate();
      readWindow();
   }

   /// The shown window holding @p component, or a null-state window while it is in none: the initializer runs
   /// before the window shows, and Application::windowContaining() refuses a component no shown window holds.
   static Window windowOf(const SafePointer<Component>& component) {
      try {
         return(Application::windowContaining(component));
      } catch (const IllegalStateException&) {
         return(Window(null));
      }
   }

   static String points(sdouble value) {
      return(String::format("{:.0f}"_s, value));
   }
};

TasksController::TasksController() : mData(SafePointer<Data>::create()) {
   Data& data = mData.get();

   data.samples();
   data.dTasks.set(SafePointer<ListModel<Task> >(data.dModel));
   data.dLanguage.set(UiStrings::locale().getLanguage().equals("ar"_s) ? 1_si : 0_si);
   data.dDarkAppearance.set(Data::darkShown());
   data.summarize();
   data.showPage(Data::TASKS);
   data.validate();

   // Each observer holds the data weakly: a bound control holds its source property, which may outlive the
   // controller, and must not keep the data alive with it.
   const WeakPointer<Data> weak(mData);

   (void)data.dDraftTitle.observe(Function<void(String)>([weak](sunused String value) mutable {
         SafePointer<Data> held = weak.lock();

         if (!held.isNull() && !held->dFilling) {
            held->dTitleTouched = true;
            held->validate();
         }
      }));
   (void)data.dDraftNotes.observe(Function<void(String)>([weak](sunused String value) mutable {
         SafePointer<Data> held = weak.lock();

         if (!held.isNull() && !held->dFilling) {
            held->validate();
         }
      }));
   (void)data.dLanguage.observe(Function<void(sint)>([](sint value) {
         // The direction follows the strings' locale: Arabic lays every page out right to left.
         UiStrings::setLocale(value == 1_si ? Locale("ar"_s) : Locale::ENGLISH());
      }));
   (void)data.dDarkAppearance.observe(Function<void(sbool)>([](sbool value) {
         ThemeManager::setMode(value ? ThemeMode::DARK : ThemeMode::LIGHT);
      }));
}

Property<SafePointer<ListModel<Task> > > TasksController::tasksProperty() {
   return(mData->dTasks);
}

sbool TasksController::headerFits(sdouble windowHeight, sdouble keyboardHeight) {
   return(keyboardHeight <= 0.0_sd || windowHeight - keyboardHeight >= HEADER_ROOM);
}

Property<sbool> TasksController::headerShownProperty() {
   return(mData->dHeaderShown);
}

Property<String> TasksController::summaryProperty() {
   return(mData->dSummary);
}

Property<sbool> TasksController::hasTasksProperty() {
   return(mData->dHasTasks);
}

Property<sbool> TasksController::emptyProperty() {
   return(mData->dEmpty);
}

Property<String> TasksController::pageTitleProperty() {
   return(mData->dPageTitle);
}

Property<sbool> TasksController::canGoBackProperty() {
   return(mData->dCanGoBack);
}

Property<sbool> TasksController::showsNavigationProperty() {
   return(mData->dShowsNavigation);
}

Property<sbool> TasksController::onTasksProperty() {
   return(mData->dOnTasks);
}

Property<sbool> TasksController::onDetailProperty() {
   return(mData->dOnDetail);
}

Property<sbool> TasksController::onSettingsProperty() {
   return(mData->dOnSettings);
}

Property<String> TasksController::draftTitleProperty() {
   return(mData->dDraftTitle);
}

Property<String> TasksController::draftNotesProperty() {
   return(mData->dDraftNotes);
}

Property<sbool> TasksController::draftDoneProperty() {
   return(mData->dDraftDone);
}

Property<String> TasksController::titleErrorProperty() {
   return(mData->dTitleError);
}

Property<sbool> TasksController::titleInvalidProperty() {
   return(mData->dTitleInvalid);
}

Property<String> TasksController::notesCountProperty() {
   return(mData->dNotesCount);
}

Property<sbool> TasksController::notesInvalidProperty() {
   return(mData->dNotesInvalid);
}

Property<sbool> TasksController::notesWithinProperty() {
   return(mData->dNotesWithin);
}

Property<sbool> TasksController::canSaveProperty() {
   return(mData->dCanSave);
}

Property<sbool> TasksController::editingProperty() {
   return(mData->dEditing);
}

Property<sint> TasksController::languageProperty() {
   return(mData->dLanguage);
}

Property<sbool> TasksController::darkAppearanceProperty() {
   return(mData->dDarkAppearance);
}

Property<String> TasksController::safeAreaTextProperty() {
   return(mData->dSafeAreaText);
}

Property<String> TasksController::keyboardTextProperty() {
   return(mData->dKeyboardText);
}

Property<String> TasksController::orientationTextProperty() {
   return(mData->dOrientationText);
}

void TasksController::showTasks() {
   mData->showPage(Data::TASKS);
}

void TasksController::showSettings() {
   mData->readWindow();
   mData->showPage(Data::SETTINGS);
}

void TasksController::addTask() {
   mData->edit(Task(null));
}

void TasksController::openChosen() {
   Data& data = mData.get();
   const SafePointer<ListView<Task> > list = data.dList.lock();

   // In a list of one choice the arrows select as they move, and a task opened on each would leave only the rows next
   // to the ends reachable: the keys open with Enter instead.
   if (list.isNull() || data.dPage != Data::TASKS || Data::drivenByKeys(SafePointer<Component>(list))) {
      return;
   }
   const sint row = list->selectedIndex();

   if (row >= 0_si && row < data.dModel->size()) {
      data.edit(data.dModel->get(row));
   }
}

void TasksController::activateChosen() {
   Data& data = mData.get();
   const SafePointer<ListView<Task> > list = data.dList.lock();

   if (list.isNull() || data.dPage != Data::TASKS) {
      return;
   }
   const sint row = list->selectedIndex() >= 0_si ? list->selectedIndex() : list->focusedIndex();

   if (row >= 0_si && row < data.dModel->size()) {
      data.edit(data.dModel->get(row));
   }
}

void TasksController::back() {
   if (mData->dPage == Data::DETAIL) {
      mData->pop();
   }
}

void TasksController::save() {
   Data& data = mData.get();

   data.dTitleTouched = true;
   data.validate();
   if (data.dPage != Data::DETAIL || !data.dCanSave.get()) {
      return;
   }
   const String title = data.dDraftTitle.get().strip();

   if (data.dEdited.isNull()) {
      data.dModel->add(Task(title, data.dDraftNotes.get(), data.dDraftDone.get()));
   } else {
      // The row shows the task's observable title and done state, so it follows these writes.
      data.dEdited.titleProperty().set(title);
      data.dEdited.notesProperty().set(data.dDraftNotes.get());
      data.dEdited.doneProperty().set(data.dDraftDone.get());
   }
   data.summarize();
   data.pop();
}

void TasksController::deleteTask() {
   Data& data = mData.get();

   if (data.dPage != Data::DETAIL || data.dEdited.isNull()) {
      return;
   }
   const sint row = data.dModel->indexOf(data.dEdited);

   data.pop();
   if (row >= 0_si) {
      (void)data.dModel->removeAt(row);
   }
   data.summarize();
   data.settleFocus();   // the last task's list hides with it
}

void TasksController::reset() {
   Data& data = mData.get();

   if (data.dPage == Data::DETAIL) {
      data.pop();
   }
   data.samples();
   data.summarize();
   data.showPage(Data::TASKS);
}

void TasksController::insetsChanged() {
   mData->readWindow();
}

void TasksController::resized() {
   mData->readWindow();
}

void TasksController::initialize(const LoadedUi& loaded) {
   Data& data = mData.get();
   // Not const: it is changed. Null when the view was loaded into another window, as the tests load it.
   SafePointer<SrishtiWindow> shell = loaded.isWindow() ? loaded.root<SafePointer<SrishtiWindow> >() :
                                      SafePointer<SrishtiWindow>(null);

   // The view is app.xml, included as "app" by the window and by the tests' harness alike.
   data.dList            = WeakPointer<ListView<Task> >(loaded.lookup<ListView<Task> >("app/tasks/taskList"_s));
   data.dTitleField      = WeakPointer<TextField>(loaded.lookup<TextField>("app/detail/titleField"_s));
   data.dBack            = WeakPointer<Component>(loaded.lookup<Component>("app/back"_s));
   data.dAdd             = WeakPointer<Component>(loaded.lookup<Component>("app/tasks/add"_s));
   data.dLanguageControl = WeakPointer<Component>(loaded.lookup<Component>("app/settings/language"_s));
   const WeakPointer<Data> weak(mData);

   data.dLocaleListener = UiStrings::addLocaleChangeListener(Function<void()>([weak]() {
         SafePointer<Data> held = weak.lock();

         if (!held.isNull()) {
            held->retranslate();
         }
      }));
   data.readWindow();
   // Android's Back button, the desktop's close button and requestClose() all ask here: a pushed page is popped
   // instead of the window closing. A view loaded into another window has no close request of its own to answer.
   if (!shell.isNull()) {
      shell->setCloseRequestHandler(Function<sbool()>([weak]() {
            SafePointer<Data> held = weak.lock();

            if (held.isNull() || held->dPage == Data::TASKS) {
               return(true);
            }
            // A pushed page pops; Settings goes back to the task list, the section the application starts on.
            if (held->dPage == Data::DETAIL) {
               held->pop();
            } else {
               held->showPage(Data::TASKS);
            }
            return(false);
         }));
   }
}
} // namespace com::example::uimarkup::mobile
