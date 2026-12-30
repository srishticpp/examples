// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LoginWindow.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The login window's view.
 */
#include "com/example/uimarkup/login/LoginWindow.hpp"

#include "com/example/uimarkup/login/LoginController.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/markup/MarkupLoadOptions.hpp"
#include "com/srishticpp/util/ResourceBundle.hpp"

namespace com::example::uimarkup::login {
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::util::ResourceBundle;

String LoginWindow::documentName() {
   return("login.xml"_s);
}

File LoginWindow::resourceDirectory() {
   return(File(File(Process::currentExecutablePath()).getParentFile(), "login"_s));
}

void LoginWindow::installStrings(const Opener& opener) {
   // The bundles are read through the same opener as the document: "strings.login" names strings/login.properties,
   // and Spanish strings/login_es.properties.
   const SafePointer<ResourceBundle::Control> control = SafePointer<ResourceBundle::Control>::create(opener);

   UiStrings::setProvider(Function<SafePointer<ResourceBundle>(Locale)>([control](Locale wanted) {
         return(ResourceBundle::getBundle("strings.login"_s, wanted, control));
      }));
   UiStrings::setLocale(Locale::ENGLISH());
}

LoadedUi LoginWindow::load(const Opener& opener) {
   return(MarkupLoader(MarkupLoadOptions().withOpener(opener)).load(documentName()));
}

Size LoginWindow::openingSize() {
   return(Size(520.0_sd, 620.0_sd));
}

Size LoginWindow::minimumSize() {
   return(Size(440.0_sd, 560.0_sd));
}

void LoginWindow::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();
   const Size minimum = minimumSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
   Window          window = loaded.window();
   const Rectangle opened = window.bounds();

   window.setMinimumSize(Size(Math::min(minimum.width(), opened.width()), Math::min(minimum.height(),
                                                                                    opened.height())));
}
} // namespace com::example::uimarkup::login
