// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Authenticator.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The service the login window asks whether a user name and password are right.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_LOGIN_AUTHENTICATOR_HPP
#define COM_EXAMPLE_UIMARKUP_LOGIN_AUTHENTICATOR_HPP

#include "com/example/uimarkup/login/AuthenticationOutcome.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Object.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::uimarkup::login {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * The service the login window asks whether a user name and password are right. An application's would go to a
 * directory or an identity provider; the example's (`FakeAuthenticator`) answers from a fixed list after a pause, so
 * the window shows its busy state without a network. An implementation answers on the UI thread, at most once per
 * attempt, and never after `cancel()`. Shared through `SafePointer`, never copied.
 */
class Authenticator : public virtual Object {
public:
   ~Authenticator() override = default;

   Authenticator(const Authenticator&)            = delete;
   Authenticator& operator=(const Authenticator&) = delete;

   /**
    * Starts judging @p userName and @p password; a check already running is given up first.
    * @param userName The user name as typed.
    * @param password The password; an implementation keeps it no longer than the check.
    * @param answer Called once on the UI thread with the outcome, unless the check is cancelled first.
    */
   virtual void authenticate(const String& userName, const String& password,
                             Function<void(AuthenticationOutcome)> answer) = 0;

   /// Gives up the check running now, if any: its answer is never called.
   virtual void cancel() = 0;

protected:
   Authenticator() = default;
};
} // namespace com::example::uimarkup::login

#endif // COM_EXAMPLE_UIMARKUP_LOGIN_AUTHENTICATOR_HPP
