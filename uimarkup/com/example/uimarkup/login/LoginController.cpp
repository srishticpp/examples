// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LoginController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The login window's controller.
 */
#include "com/example/uimarkup/login/LoginController.hpp"

#include "com/example/uimarkup/login/FakeAuthenticator.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/FocusManager.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/MessageType.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/event/ListenerRegistration.hpp"

namespace com::example::uimarkup::login {
using com::srishticpp::time::Duration;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::control::MessageType;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::event::ListenerRegistration;

struct LoginController::Data {
   Property<String>           dUserName { String::EMPTY };
   Property<String>           dPassword { String::EMPTY };
   Property<sbool>            dRemember { false };
   Property<sint>             dLanguage { 0_si };
   Property<sbool>            dBusy { false };
   Property<sbool>            dIdle { true };
   Property<String>           dUserNameError { String::EMPTY };
   Property<String>           dPasswordError { String::EMPTY };
   Property<sbool>            dMessageShown { false };
   Property<sbool>            dSignedIn { false };
   Property<sbool>            dSignedOut { true };
   Property<String>           dWelcome { String::EMPTY };
   SafePointer<TextField>     dUserField { null };
   SafePointer<PasswordField> dPasswordField { null };
   SafePointer<Banner>        dBanner { null };
   SafePointer<Button>        dCancelButton { null };
   WeakPointer<SrishtiWindow> dShell;
   SafePointer<Authenticator> dAuthenticator {
      SafePointer<Authenticator>(SafePointer<FakeAuthenticator>::create(Duration::ofMillis(900_sl)))
   };
   /// The keys of the texts the controller shows, looked up again when the language changes; empty for none.
   String                     dUserNameErrorKey { String::EMPTY };
   String                     dPasswordErrorKey { String::EMPTY };
   String                     dMessageKey { String::EMPTY };
   /// The name the welcome greets, as typed when the check was asked for.
   String                     dSignedInName { String::EMPTY };
   /// Which check an answer belongs to: an answer to an earlier one, given up or overtaken, is ignored.
   sint                       dAttempt { 0_si };
   /// Set while signIn() commits the fields itself: the refused commit fires the field's action, which is signIn().
   sbool                      dJudging { false };
   ListenerRegistration       dLocaleListener { null };

   ~Data() {
      if (!dLocaleListener.isNull()) {
         dLocaleListener.close();
      }
   }

   void setBusy(sbool busy) {
      dBusy.set(busy);
      dIdle.set(!busy);
   }

   void setSignedIn(sbool signedIn) {
      dSignedIn.set(signedIn);
      dSignedOut.set(!signedIn);
   }

   /// Shows @p key in the banner as @p kind, or hides the banner when @p key is empty.
   void showMessage(const String& key, MessageType kind) {
      dMessageKey = key;
      if (!dBanner.isNull()) {
         dBanner->setKind(kind);
      }
      refreshTexts();
   }

   void setFieldErrors(const String& userNameKey, const String& passwordKey) {
      dUserNameErrorKey = userNameKey;
      dPasswordErrorKey = passwordKey;
      refreshTexts();
   }

   /**
    * Each field's error from whether it wears the error border: a field marks itself refused when it is committed or
    * left holding text its rule does not accept, and keeps the mark until its text is acceptable, so the error under
    * it says why for exactly as long as the border shows.
    */
   void judgeFields() {
      const sbool userRefused     = dUserField->isCommitRefused();
      const sbool passwordRefused = dPasswordField->isCommitRefused();

      setFieldErrors(!userRefused ? String::EMPTY
                     : dUserName.get().trim().isEmpty() ? "login.error.userName.required"_s
                                                        : "login.error.userName.invalid"_s,
                     !passwordRefused ? String::EMPTY
                     : dPassword.get().isEmpty() ? "login.error.password.required"_s : "login.error.password.short"_s);
   }

   /// Every text the controller set, from its key, in the language in force now.
   void refreshTexts() {
      dUserNameError.set(dUserNameErrorKey.isEmpty() ? String::EMPTY : UiStrings::of(dUserNameErrorKey));
      dPasswordError.set(dPasswordErrorKey.isEmpty() ? String::EMPTY : UiStrings::of(dPasswordErrorKey));
      if (!dBanner.isNull() && !dMessageKey.isEmpty()) {
         dBanner->setMessage(UiStrings::of(dMessageKey));
      }
      dMessageShown.set(!dMessageKey.isEmpty());
      dWelcome.set(dSignedInName.isEmpty() ? String::EMPTY : UiStrings::of("login.welcome"_s, dSignedInName));
      // The document's title is a constructor argument, which a change of language does not reach: word it again.
      SafePointer<SrishtiWindow> shell = dShell.lock();

      if (!shell.isNull()) {
         shell->setTitle(UiStrings::of("login.window.title"_s));
      }
   }

   void focus(const SafePointer<Component>& component) {
      SafePointer<SrishtiWindow> shell = dShell.lock();

      if (!shell.isNull() && !component.isNull()) {
         (void)shell->window().focusManager().requestFocus(component);
      }
   }

   /// The authenticator's answer to the check it was asked for.
   void answer(AuthenticationOutcome outcome) {
      setBusy(false);
      dPassword.set(String::EMPTY);
      if (outcome == AuthenticationOutcome::ACCEPTED) {
         dSignedInName = dUserName.get().trim();
         showMessage(String::EMPTY, MessageType::SUCCESS);
         setSignedIn(true);
         return;
      }
      if (outcome == AuthenticationOutcome::UNAVAILABLE) {
         showMessage("login.message.unavailable"_s, MessageType::WARNING);
      } else {
         showMessage("login.message.rejected"_s, MessageType::ERROR);
      }
      focus(SafePointer<Component>(dPasswordField));
   }
};

LoginController::LoginController() : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);

   (void)mData->dLanguage.observe(Function<void(sint)>([](sint index) {
         const Array<Locale> offered = LoginController::languages();

         if (index >= 0_si && index < offered.length()) {
            UiStrings::setLocale(offered[index]);
         }
      }));
   // A field's text changed by the reader is judged again: its error goes when the text is acceptable and the border
   // with it, and otherwise says what is wrong with the text now there.
   const Function<void(String)> judge([weak](String) {
                                      SafePointer<Data> data = weak.lock();

                                      if (!data.isNull() && !data->dUserField.isNull() && !data->dPasswordField.isNull()) {
                                         data->judgeFields();
                                      }
         });

   (void)mData->dUserName.observe(judge);
   (void)mData->dPassword.observe(judge);
}

Property<String> LoginController::userNameProperty() {
   return(mData->dUserName);
}

Property<String> LoginController::passwordProperty() {
   return(mData->dPassword);
}

Property<sbool> LoginController::rememberProperty() {
   return(mData->dRemember);
}

Property<sint> LoginController::languageProperty() {
   return(mData->dLanguage);
}

ReadOnlyProperty<sbool> LoginController::busyProperty() {
   return(mData->dBusy.asReadOnly());
}

ReadOnlyProperty<sbool> LoginController::idleProperty() {
   return(mData->dIdle.asReadOnly());
}

ReadOnlyProperty<String> LoginController::userNameErrorProperty() {
   return(mData->dUserNameError.asReadOnly());
}

ReadOnlyProperty<String> LoginController::passwordErrorProperty() {
   return(mData->dPasswordError.asReadOnly());
}

ReadOnlyProperty<sbool> LoginController::messageShownProperty() {
   return(mData->dMessageShown.asReadOnly());
}

ReadOnlyProperty<sbool> LoginController::signedInProperty() {
   return(mData->dSignedIn.asReadOnly());
}

ReadOnlyProperty<sbool> LoginController::signedOutProperty() {
   return(mData->dSignedOut.asReadOnly());
}

ReadOnlyProperty<String> LoginController::welcomeProperty() {
   return(mData->dWelcome.asReadOnly());
}

SafePointer<TextField> LoginController::userField() const {
   return(mData->dUserField);
}

void LoginController::setUserField(SafePointer<TextField> field) {
   mData->dUserField = field;
}

SafePointer<PasswordField> LoginController::passwordField() const {
   return(mData->dPasswordField);
}

void LoginController::setPasswordField(SafePointer<PasswordField> field) {
   mData->dPasswordField = field;
}

SafePointer<Banner> LoginController::banner() const {
   return(mData->dBanner);
}

void LoginController::setBanner(SafePointer<Banner> banner) {
   mData->dBanner = banner;
}

SafePointer<Button> LoginController::cancelButton() const {
   return(mData->dCancelButton);
}

void LoginController::setCancelButton(SafePointer<Button> button) {
   mData->dCancelButton = button;
}

void LoginController::signIn() {
   Data& data = mData.get();

   if (data.dJudging || data.dBusy.get() || data.dSignedIn.get()) {
      return;
   }
   // The validators judged every keystroke; a value they did not accept is too short to commit. Committing it here
   // marks the field with the error border, as Enter in it does.
   data.dJudging = true;
   const sbool userNameAccepted = data.dUserField->commitInput();
   const sbool passwordAccepted = data.dPasswordField->commitInput();

   data.dJudging = false;
   const sbool  userNameEmpty = data.dUserName.get().trim().isEmpty();
   const sbool  passwordEmpty = data.dPassword.get().isEmpty();
   const String userNameKey   = userNameEmpty ? "login.error.userName.required"_s
                               : userNameAccepted ? String::EMPTY : "login.error.userName.invalid"_s;
   const String passwordKey = passwordEmpty ? "login.error.password.required"_s
                              : passwordAccepted ? String::EMPTY : "login.error.password.short"_s;

   data.setFieldErrors(userNameKey, passwordKey);
   if (!userNameKey.isEmpty() || !passwordKey.isEmpty()) {
      data.showMessage(String::EMPTY, MessageType::ERROR);
      data.focus(!userNameKey.isEmpty() ? SafePointer<Component>(data.dUserField)
                                        : SafePointer<Component>(data.dPasswordField));
      return;
   }
   data.showMessage("login.message.checking"_s, MessageType::INFORMATION);
   data.setBusy(true);
   // The field that held the focus is disabled now, and a key with no focus reaches no handler: Cancel takes it.
   data.focus(SafePointer<Component>(data.dCancelButton));
   const sint attempt = ++data.dAttempt;
   const WeakPointer<Data> weak(mData);

   data.dAuthenticator->authenticate(data.dUserName.get().trim(), data.dPassword.get(),
                                     Function<void(AuthenticationOutcome)>([weak, attempt](
                                                                              AuthenticationOutcome outcome) {
         SafePointer<Data> answered = weak.lock();

         // An answer to a check given up or overtaken says nothing about the form as it is now.
         if (!answered.isNull() && answered->dAttempt == attempt && answered->dBusy.get()) {
            answered->answer(outcome);
         }
      }));
}

void LoginController::cancel() {
   Data& data = mData.get();

   if (data.dBusy.get()) {
      ++data.dAttempt;
      data.dAuthenticator->cancel();
      data.setBusy(false);
      data.showMessage("login.message.cancelled"_s, MessageType::INFORMATION);
      data.focus(SafePointer<Component>(data.dUserField));
      return;
   }
   if (data.dSignedIn.get()) {
      return;
   }
   data.dPassword.set(String::EMPTY);
   // The red borders go with the errors. A refused field keeps its border until it is given text, and a bound
   // property set to the text it already holds -- an empty password, the user name Escape keeps -- gives it none: hand
   // each field its text again.
   data.dUserField->setText(data.dUserField->text());
   data.dPasswordField->setText(String::EMPTY);
   // Last: the password's change above judged the fields while they still wore their marks.
   data.setFieldErrors(String::EMPTY, String::EMPTY);
   data.showMessage(String::EMPTY, MessageType::INFORMATION);
}

void LoginController::signOut() {
   Data& data = mData.get();

   data.dSignedInName = String::EMPTY;
   data.setSignedIn(false);
   data.showMessage("login.message.signedOut"_s, MessageType::INFORMATION);
   data.focus(SafePointer<Component>(data.dPasswordField));
}

void LoginController::fieldLeft() {
   mData->judgeFields();
}

void LoginController::keyPressed(SafePointer<KeyEvent> event) {
   if (event->key().equals("Escape"_s) && !event->repeat()) {
      cancel();
      event->consume();
   }
}

void LoginController::initialize(const LoadedUi& loaded) {
   const WeakPointer<Data> weak(mData);

   mData->dShell          = loaded.root<SafePointer<SrishtiWindow> >();
   mData->dLocaleListener = UiStrings::addLocaleChangeListener(Function<void()>([weak]() {
         SafePointer<Data> data = weak.lock();

         if (!data.isNull()) {
            data->refreshTexts();
         }
      }));
   // The segmented control shows the language in force when the window opens, which the bundle provider chose.
   const Array<Locale> offered = languages();

   for (sint i = 0_si; i < offered.length(); ++i) {
      if (offered[i].getLanguage().equals(UiStrings::locale().getLanguage())) {
         mData->dLanguage.set(i);
      }
   }
   mData->refreshTexts();
}

SafePointer<Authenticator> LoginController::authenticator() const {
   return(mData->dAuthenticator);
}

void LoginController::setAuthenticator(SafePointer<Authenticator> value) {
   value.requireNonNull("value");
   mData->dAuthenticator->cancel();
   mData->dAuthenticator = value;
}

Array<Locale> LoginController::languages() {
   return(Array<Locale>::of(Locale::ENGLISH(), Locale("es"_s), Locale("ar"_s)));
}
} // namespace com::example::uimarkup::login
