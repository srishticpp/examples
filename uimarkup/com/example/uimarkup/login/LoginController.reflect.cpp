// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LoginController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the login window's controller: what its document may bind, inject and call.
 */

#include "com/example/uimarkup/login/LoginController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// Each member a document names is approved here: a binding source with SA_UiBindable, an injection point with
// SA_UiInject, a handler with SA_UiHandler. setAuthenticator() is not reflected, so no document can reach it.
SR_CLASS(::com::example::uimarkup::login::LoginController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(userNameProperty,
      SA_UiBindable()
   ),
   SR_METHOD(passwordProperty,
      SA_UiBindable()
   ),
   SR_METHOD(rememberProperty,
      SA_UiBindable()
   ),
   SR_METHOD(languageProperty,
      SA_UiBindable()
   ),
   SR_METHOD(busyProperty,
      SA_UiBindable()
   ),
   SR_METHOD(idleProperty,
      SA_UiBindable()
   ),
   SR_METHOD(userNameErrorProperty,
      SA_UiBindable()
   ),
   SR_METHOD(passwordErrorProperty,
      SA_UiBindable()
   ),
   SR_METHOD(messageShownProperty,
      SA_UiBindable()
   ),
   SR_METHOD(signedInProperty,
      SA_UiBindable()
   ),
   SR_METHOD(signedOutProperty,
      SA_UiBindable()
   ),
   SR_METHOD(welcomeProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(userField, setUserField,
      SA_UiInject(required)
   ),
   SR_PROPERTY(passwordField, setPasswordField,
      SA_UiInject(required)
   ),
   SR_PROPERTY(banner, setBanner,
      SA_UiInject(required)
   ),
   SR_PROPERTY(cancelButton, setCancelButton,
      SA_UiInject(required)
   ),
   SR_METHOD(signIn,
      SA_UiHandler()
   ),
   SR_METHOD(cancel,
      SA_UiHandler()
   ),
   SR_METHOD(signOut,
      SA_UiHandler()
   ),
   SR_METHOD(fieldLeft,
      SA_UiHandler()
   ),
   SR_METHOD(keyPressed,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
