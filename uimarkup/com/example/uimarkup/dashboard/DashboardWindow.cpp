// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DashboardWindow.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The store dashboard's view.
 */

#include "com/example/uimarkup/dashboard/DashboardWindow.hpp"
#include "com/example/uimarkup/dashboard/DashboardController.hpp"
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/util/ResourceBundle.hpp"

namespace com::example::uimarkup::dashboard {
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::util::ResourceBundle;

File DashboardWindow::resources() {
   return(File(File(Process::currentExecutablePath()).getParentFile(), "dashboard"_s));
}

void DashboardWindow::installTranslations(const File& directory) {
   // i18n.Messages in French is i18n/Messages_fr.properties, read through the same confined opener as the document.
   const SafePointer<ResourceBundle::Control> control =
      SafePointer<ResourceBundle::Control>::create(ConfinedDirectory(directory).opener());

   UiStrings::setProvider(Function<SafePointer<ResourceBundle>(Locale)>([control](Locale wanted) {
         return(ResourceBundle::getBundle("i18n.Messages"_s, wanted, control));
      }));
}

LoadedUi DashboardWindow::load(const File& directory) {
   return(MarkupLoader(MarkupLoadOptions().withOpener(ConfinedDirectory(directory).opener())).load("dashboard.xml"_s));
}

Size DashboardWindow::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

Size DashboardWindow::minimumSize() {
   return(Size(1040.0_sd, 600.0_sd));
}

void DashboardWindow::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();   // not const: it is changed
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
   Window window = shell->window();   // made by show(): a handle, and the window itself is changed

   window.setMinimumSize(minimumSize());
}
} // namespace com::example::uimarkup::dashboard
