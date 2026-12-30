// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's OAuth tab.
#pragma once
#ifndef COM_EXAMPLE_UI_CONTROLS_OAUTHPANE_HPP
#define COM_EXAMPLE_UI_CONTROLS_OAUTHPANE_HPP

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/oauth/OAuthClient.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {
/// @cond INTERNAL
using com::srishticpp::concurrent::CompletableFuture;
using com::srishticpp::lang::Array;
using com::srishticpp::lang::DynamicArray;
using com::srishticpp::lang::Function;
using com::srishticpp::lang::null;
// No using-declaration of operator""_s here: MSVC cannot deduce the literal operator template through one, at
// namespace scope (C2672 on every literal in the namespace) or at block scope (C3688). OAuthPane.tpp spells no
// literal; its message comes from SignInAttempt::throwCancelled() in the .cpp.
using com::srishticpp::lang::SafePointer;
using com::srishticpp::lang::sbool;
using com::srishticpp::lang::String;
using com::srishticpp::lang::WeakPointer;
using com::srishticpp::oauth::IdToken;
using com::srishticpp::oauth::OAuthClient;
using com::srishticpp::oauth::TokenResponse;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::LogView;
using com::srishticpp::ui::event::EventQueue;
/// @endcond

/**
 * The OAuth tab: sign in to an OpenID Connect provider named by its issuer, with a client identifier registered there
 * -- in the reader's own browser, coming back to a loopback address, or with a code typed on another device -- then
 * refresh the tokens, read the user info and revoke. The provider's endpoints are discovered from the issuer; a client
 * registered as confidential also needs its secret. No provider is built in, and nothing is stored: the tokens live
 * as long as the window.
 */
class OAuthPane final {
public:
   OAuthPane() = delete;

   /** The tab's content, writing what happens to @p log. */
   static SafePointer<Component> create(SafePointer<LogView> log);

private:
   /** What the tab holds between presses, on the UI thread alone: each array has at most one element. */
   using Clients = SafePointer<DynamicArray<OAuthClient> >;
   using Tokens  = SafePointer<DynamicArray<TokenResponse> >;
   using People  = SafePointer<DynamicArray<IdToken> >;
   /** The UI thread owns cancellation state; the worker waits for each future off the UI thread. */
   class SignInAttempt final {
public:
      template<typename T>
      T await(EventQueue queue, Function<CompletableFuture<T>()> start);

      void cancel();
      sbool isCancelled() const;

private:
      /** Throws the CancellationException await() answers a cancelled phase with. */
      [[noreturn]] static void throwCancelled();

      Function<void()> mCancel;
      sbool mCancelled = false;
   };

   class RefreshOperation;
   class SessionState;
   using Attempt = SafePointer<SignInAttempt>;
   using Pending = SafePointer<DynamicArray<Attempt> >;
   using Session = SafePointer<SessionState>;

   /**
    * Discovers the provider at @p issuer and signs in, in the browser or (@p device) with a code, for @p scopes; on
    * a thread of its own, keeping what it got in @p clients, @p tokens and @p people and showing who signed in on
    * @p who. The active phase of @p attempt can be cancelled through @p pending.
    */
   static void signIn(EventQueue queue, WeakPointer<LogView> log, String issuer, String clientId, String secret,
                      Array<String> scopes, sbool device, Clients clients, Tokens tokens, People people,
                      Pending pending, Attempt attempt, Session session, WeakPointer<Label> who);

   /** Revokes the grant of @p tokens using @p client, off the UI thread. */
   static void revoke(EventQueue queue, WeakPointer<LogView> log, OAuthClient client, TokenResponse tokens);

   /** The words of @p text, the scopes as the reader typed them. */
   static Array<String> wordsOf(const String& text);

   /** Who @p person is, in a line: name, email and subject, as much as the provider shared. */
   static String describe(const IdToken& person);
};
} // namespace com::example::ui::controls

#include "com/example/ui/controls/OAuthPane.tpp"
#endif
