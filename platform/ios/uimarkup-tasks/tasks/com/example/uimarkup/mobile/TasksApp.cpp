// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: TasksApp.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The Tasks mobile application's start.
 */

#include "com/example/uimarkup/mobile/TasksApp.hpp"
#include "com/example/uimarkup/mobile/MobileResources.hpp"
#include "com/example/uimarkup/mobile/Task.hpp"
#include "com/example/uimarkup/mobile/TasksController.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/control/ListView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/markup/MarkupRegistry.hpp"
#include "com/srishticpp/util/ResourceBundle.hpp"

namespace com::example::uimarkup::mobile {
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::control::ListView;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::markup::MarkupRegistry;
using com::srishticpp::util::ResourceBundle;

void TasksApp::registerTypes() {
   static const sbool registered = []() {
                                      // A template instantiation is a tag only when the application registers it.
                                      (void)MarkupRegistry::registerComponent<ListView<Task> >();
                                      return(true);
                                   }();

   (void)registered;
}

void TasksApp::installTranslations() {
   // The bundles are read through the same opener as the documents: i18n.Messages in Arabic is
   // i18n/Messages_ar.properties, falling back to i18n/Messages.properties, and then to the module's own English.
   const SafePointer<ResourceBundle::Control> control =
      SafePointer<ResourceBundle::Control>::create(MobileResources::opener());

   UiStrings::setProvider(Function<SafePointer<ResourceBundle>(Locale)>([control](Locale wanted) {
         return(ResourceBundle::getBundle("i18n.Messages"_s, wanted, control));
      }));
}

LoadedUi TasksApp::load() {
   return(MarkupLoader(MarkupLoadOptions().withOpener(MobileResources::opener())).load("ui/main.xml"_s));
}

Size TasksApp::openingSize() {
   return(Size(390.0_sd, 760.0_sd));
}

void TasksApp::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();   // not const: it is changed
   const Size opening = openingSize();

   // On a phone the window is the screen and this size is not asked for.
   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
}
} // namespace com::example::uimarkup::mobile
