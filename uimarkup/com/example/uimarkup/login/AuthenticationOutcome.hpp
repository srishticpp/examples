// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: AuthenticationOutcome.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: What an authenticator answers about one sign-in attempt.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_LOGIN_AUTHENTICATIONOUTCOME_HPP
#define COM_EXAMPLE_UIMARKUP_LOGIN_AUTHENTICATIONOUTCOME_HPP

namespace com::example::uimarkup::login {
/// What an authenticator answers about one sign-in attempt.
enum class AuthenticationOutcome {
   ACCEPTED,    ///< The credentials are right: the reader is signed in.
   REJECTED,    ///< The user name or the password is wrong; which one is not said.
   UNAVAILABLE  ///< The service could not answer; the credentials were not judged.
};
} // namespace com::example::uimarkup::login

#endif // COM_EXAMPLE_UIMARKUP_LOGIN_AUTHENTICATIONOUTCOME_HPP
