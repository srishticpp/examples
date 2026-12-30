// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: FakeAuthenticator.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The login example's authenticator: a fixed list of accounts, answered after a pause, no network.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_LOGIN_FAKEAUTHENTICATOR_HPP
#define COM_EXAMPLE_UIMARKUP_LOGIN_FAKEAUTHENTICATOR_HPP

#include "com/example/uimarkup/login/Authenticator.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/time/Duration.hpp"

namespace com::example::uimarkup::login {
/// @cond INTERNAL
using com::srishticpp::time::Duration;
/// @endcond

/**
 * The login example's authenticator. It knows two accounts -- `ada` with the password `lovelace1`, and `grace` with
 * `hopper12` -- answers `UNAVAILABLE` for the user name `offline`, and `REJECTED` for anything else, each after the
 * pause it was made with, on the UI thread, through `EventQueue::schedule`. It opens no connection and stores no
 * password: the one it is given lives as long as the scheduled answer.
 */
class FakeAuthenticator : public DefaultObject, public Authenticator {
public:
   /// An authenticator that answers @p delay after it is asked.
   explicit FakeAuthenticator(Duration delay);

   void authenticate(const String& userName, const String& password,
                     Function<void(AuthenticationOutcome)> answer) override;

   void cancel() override;

   /// What the fixed list says about @p userName and @p password, without the pause.
   static AuthenticationOutcome judge(const String& userName, const String& password);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::login

#endif // COM_EXAMPLE_UIMARKUP_LOGIN_FAKEAUTHENTICATOR_HPP
