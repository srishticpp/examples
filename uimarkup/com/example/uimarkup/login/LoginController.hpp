// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LoginController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The login window's controller: the credentials, their checks, the busy state and the answer.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_LOGIN_LOGINCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_LOGIN_LOGINCONTROLLER_HPP

#include "com/example/uimarkup/login/Authenticator.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/ReadOnlyProperty.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/Banner.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/PasswordField.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/event/KeyEvent.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"
#include "com/srishticpp/lang/Locale.hpp"

namespace com::example::uimarkup::login {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::Banner;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::PasswordField;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::event::KeyEvent;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The login window's controller. The document binds its fields two ways to `userName` and `password`, its error
 * lines to the `...Error` properties, and the enabled state of everything a reader could change to `idle`, so the
 * whole form is locked while a check runs and the spinner (bound to `busy`) turns. The fields' validators, declared in
 * the document, refuse characters a user name cannot hold and mark a value too short to commit; `signIn()` judges the
 * fields again, so a reader who presses the button rather than Enter gets the same answer. Enter in either field signs
 * in, and Escape -- seen by the window, wherever the focus is -- gives up a check that is running, or else clears the
 * errors and the password. Every text the controller shows comes through `UiStrings`, and is looked up again when the
 * language changes. The authenticator is the application's; the example's is `FakeAuthenticator`.
 */
class LoginController : public DefaultObject {
public:
   LoginController();

   /// The user name, edited by its field (two-way).
   Property<String> userNameProperty();

   /// The password, edited by its field (two-way). Cleared after every answer.
   Property<String> passwordProperty();

   /// Whether to stay signed in: the check box's (two-way). The fake service keeps no session, so nothing reads it;
   /// a real application would hand it to its authenticator.
   Property<sbool> rememberProperty();

   /// The language, an index into `languages()`: the segmented control's (two-way).
   Property<sint> languageProperty();

   /// Whether a check is running: the spinner turns while it is.
   ReadOnlyProperty<sbool> busyProperty();

   /// Whether no check is running: the inputs and the sign-in button are enabled while it is.
   ReadOnlyProperty<sbool> idleProperty();

   /// What is wrong with the user name; empty when nothing is. Its line keeps its room either way, so an error that
   /// comes as the focus leaves the field moves nothing under the pointer.
   ReadOnlyProperty<String> userNameErrorProperty();

   /// What is wrong with the password; empty when nothing is.
   ReadOnlyProperty<String> passwordErrorProperty();

   /// Whether the banner above the form shows: an answer, a refusal or a cancellation.
   ReadOnlyProperty<sbool> messageShownProperty();

   /// Whether the reader is signed in: the welcome panel shows while they are, the form while they are not.
   ReadOnlyProperty<sbool> signedInProperty();

   /// The opposite of `signedIn`.
   ReadOnlyProperty<sbool> signedOutProperty();

   /// The welcome panel's greeting.
   ReadOnlyProperty<String> welcomeProperty();

   /// Injection point `userField`.
   SafePointer<TextField> userField() const;

   /// Sets injection point `userField`.
   void setUserField(SafePointer<TextField> field);

   /// Injection point `passwordField`.
   SafePointer<PasswordField> passwordField() const;

   /// Sets injection point `passwordField`.
   void setPasswordField(SafePointer<PasswordField> field);

   /// Injection point `banner`: the message above the form, whose text and kind the controller sets.
   SafePointer<Banner> banner() const;

   /// Sets injection point `banner`.
   void setBanner(SafePointer<Banner> banner);

   /// Injection point `cancelButton`: the one control left enabled while a check runs, which takes the focus then, so
   /// Escape still reaches the window when the fields that held the focus are disabled.
   SafePointer<Button> cancelButton() const;

   /// Sets injection point `cancelButton`.
   void setCancelButton(SafePointer<Button> button);

   /// Handler of the sign-in button and of Enter in either field: judges the fields and asks the authenticator.
   void signIn();

   /// Handler of the cancel button, and of Escape: gives up the running check, or clears the errors and password.
   void cancel();

   /// Handler of the welcome panel's sign-out button: back to the form, the user name kept.
   void signOut();

   /// Handler of either field losing the focus: a field left holding text its rule refuses is marked, and says why.
   void fieldLeft();

   /// Handler of the window's key presses: Escape cancels, wherever the focus is.
   void keyPressed(SafePointer<KeyEvent> event);

   /// The initializer: hears language changes, so the texts the controller set follow them.
   void initialize(const LoadedUi& loaded);

   /// The authenticator the controller asks. A `FakeAuthenticator` with a 900 ms pause until another is set.
   SafePointer<Authenticator> authenticator() const;

   /// Sets the authenticator; a test sets one it answers itself.
   void setAuthenticator(SafePointer<Authenticator> value);

   /// The languages the segmented control offers, in its order: English, Spanish, Arabic.
   static Array<Locale> languages();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::login

#endif // COM_EXAMPLE_UIMARKUP_LOGIN_LOGINCONTROLLER_HPP
