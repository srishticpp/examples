// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: a login window in markup, with its logic in a C++ controller.
//
// The window is ui/login.xml: a credentials form whose fields are bound two ways to the controller, validated by the
// validators the document declares, styled by ui/styles/login.css in light and dark, and worded by the string bundles
// in ui/strings in English, Spanish and Arabic (which lays the window out right to left). Enter signs in; Escape gives
// up a check that is running. The authenticator is a fake with no network: sign in as "ada" with "lovelace1", or as
// "offline" to see the service unavailable. Everything is read through one opener confined to the copied ui directory.
#include "com/example/uimarkup/login/LoginWindow.hpp"
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupException.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupDiagnostic;
using com::srishticpp::ui::markup::MarkupException;

namespace com::example::uimarkup::login {

/// Installs the strings, loads ui/login.xml and shows its window, or reports why it could not.
class LoginApp {
public:
   static void main(sunused const Array<String>& args) {
      const LoginWindow::Opener opener = ConfinedDirectory(LoginWindow::resourceDirectory()).opener();

      LoginWindow::installStrings(opener);
      try {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& loaded = StaticObject<LoadedUi>::of(LoginWindow::load(opener));

         LoginWindow::open(loaded);
      } catch (const MarkupException& failure) {
         for (const MarkupDiagnostic& each : failure.diagnostics()) {
            System::err.println(each.toString());
         }
         Application::exit();
      }
   }
};
} // namespace com::example::uimarkup::login

SRISHTI_UI_MAIN(com::example::uimarkup::login::LoginApp)
