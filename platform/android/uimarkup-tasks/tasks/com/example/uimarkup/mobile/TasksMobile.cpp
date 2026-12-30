// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: a complete mobile application in markup -- Tasks.
//
// The views are markup (resources/ui/*.xml): a header with Back, a list of tasks drawn by an item template, a detail
// page that edits a task through two-way bindings and validates it as it is typed, a settings page, and a bottom
// navigation bar. TasksController holds the logic: navigation, the model, the draft and its validation, the language
// and the appearance. One style sheet of theme tokens (resources/ui/mobile.css) serves the light and the dark
// appearance; every string is the application's translation (%key in the documents, UiStrings in the controller),
// in English or Arabic, and Arabic lays every page out right to left. Documents, style sheet and translations are all
// read through one opener -- nothing else touches a file -- and the build compiles them in, so the program is the
// same on a desktop, an iPhone and an Android phone.
//
// On a phone the window keeps its content inside the safe area and above the soft keyboard, and the detail page's
// scroll view keeps the focused field in sight; Android's Back pops the detail page. On a desktop the window opens
// at a phone's size. Settings shows what the device reports: the safe area, the keyboard, the shape of the window.
#include "com/example/uimarkup/mobile/TasksApp.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupException.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupDiagnostic;
using com::srishticpp::ui::markup::MarkupException;

namespace com::example::uimarkup::mobile {

/// Loads the Tasks window and shows it, or reports why it could not.
class TasksMobile {
public:
   static void main(sunused const Array<String>& args) {
      TasksApp::registerTypes();
      TasksApp::installTranslations();
      try {
         // Kept for the life of the program: the window, its bindings and its controller live with the LoadedUi.
         // Loaded afresh each time main() runs, as it does again on Android when the activity is made again.
         static LoadedUi& loaded = StaticObject<LoadedUi>::of(null);

         loaded = TasksApp::load();
         TasksApp::open(loaded);
      } catch (const MarkupException& failure) {
         for (const MarkupDiagnostic& each : failure.diagnostics()) {
            System::err.println(each.toString());
         }
         Application::exit();
      }
   }
};
} // namespace com::example::uimarkup::mobile

SRISHTI_UI_MAIN(com::example::uimarkup::mobile::TasksMobile)
