// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LoginWindow.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The login window's view: its registrations, its strings, its load and how its window opens.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_LOGIN_LOGINWINDOW_HPP
#define COM_EXAMPLE_UIMARKUP_LOGIN_LOGINWINDOW_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::login {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The login window's view, shared by the program and its tests. Every file it reads -- `login.xml`, the style sheet
 * `styles/login.css` and the string bundles `strings/login*.properties` -- is read by logical name through one opener,
 * confined to the directory the build copies `ui/` into. A static-only class.
 */
class LoginWindow final {
public:
   LoginWindow() = delete;

   /// The opener's signature: a logical resource name in, a stream or null out.
   using Opener = Function<SafePointer<InputStream>(String)>;

   /// The name the document is loaded by.
   static String documentName();

   /// The directory the build copies the example's `ui/` into: `login`, beside the executable.
   static File resourceDirectory();

   /**
    * Makes the example's strings what `UiStrings` answers: the bundle family `strings/login` read through @p opener,
    * in the language `UiStrings::setLocale()` names, falling back to the English base bundle and then to the module's
    * own English. Starts in English whatever the machine's language, so the window opens as its language picker says.
    */
   static void installStrings(const Opener& opener);

   /// Loads the document through @p opener, with its style sheet; the strings must be installed first.
   static LoadedUi load(const Opener& opener);

   /// The size the window opens at, before the shell fits it to the screen.
   static Size openingSize();

   /// The smallest size the window may be dragged to, unless it opened smaller on a small screen.
   static Size minimumSize();

   /// Opens the loaded document's window at `openingSize()`, then holds it to `minimumSize()`.
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::uimarkup::login

#endif // COM_EXAMPLE_UIMARKUP_LOGIN_LOGINWINDOW_HPP
