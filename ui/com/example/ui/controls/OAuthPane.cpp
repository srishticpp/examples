// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's OAuth tab.
#include "com/example/ui/controls/OAuthPane.hpp"

#include "com/example/ui/controls/ModuleTasks.hpp"
#include "com/srishticpp/concurrent/CancellationException.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::oauth;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using com::srishticpp::concurrent::CancellationException;
using com::srishticpp::json::JsonObject;
using com::srishticpp::net::URI;

namespace com::example::ui::controls {

void OAuthPane::SignInAttempt::cancel() {
   mCancelled = true;
   if (!mCancel.isNull()) {
      mCancel.apply();
   }
}

sbool OAuthPane::SignInAttempt::isCancelled() const {
   return(mCancelled);
}

void OAuthPane::SignInAttempt::throwCancelled() {
   throw CancellationException("OAuth sign-in cancelled"_s);
}

class OAuthPane::RefreshOperation final {
public:
   sbool mRevokeRequested = false;
};

class OAuthPane::SessionState final {
public:
   slong mRevision = 0_sl;
   SafePointer<RefreshOperation> mRefresh;
};

SafePointer<Component> OAuthPane::create(SafePointer<LogView> log) {
   SafePointer<Column>        pane   = SafePointer<Column>::create(10.0_sd);
   SafePointer<FormLayout>    form   = SafePointer<FormLayout>::create();
   SafePointer<TextField>     issuer = SafePointer<TextField>::create(String::EMPTY);
   SafePointer<TextField>     client = SafePointer<TextField>::create(String::EMPTY);
   SafePointer<PasswordField> secret = SafePointer<PasswordField>::create();
   SafePointer<TextField>     scopes = SafePointer<TextField>::create("openid email profile"_s);
   SafePointer<Label>         who    = SafePointer<Label>::create("Nobody is signed in"_s);
   // Wrapped: on a phone the sign-in buttons ran past the edge, Cancel cut to "Ca".
   SafePointer<WrapLayout> signing = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
   SafePointer<WrapLayout> after   = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
   SafePointer<Label>      note    = SafePointer<Label>::create(
      "Register http://127.0.0.1/callback as the client's redirect for the browser sign-in."_s);
   const EventQueue             queue = EventQueue::current();
   const WeakPointer<LogView>   weakLog(log);
   const WeakPointer<TextField> weakIssuer(issuer);
   const WeakPointer<TextField> weakClient(client);
   const WeakPointer<TextField> weakScopes(scopes);
   const WeakPointer<Label>     weakWho(who);
   // Held weakly by the buttons' own closures, as every control here is: a closure holding its window keeps it.
   const WeakPointer<PasswordField> weakSecret(secret);
   Clients clients = Clients::create();
   Tokens  tokens  = Tokens::create();
   People  people  = People::create();
   Pending pending = Pending::create();
   Session session = Session::create();

   issuer->setPlaceholder("https://accounts.example.com"_s);
   client->setPlaceholder("the client identifier the provider gave"_s);
   secret->setPlaceholder("only for a confidential client"_s);
   // Both sign-ins read the same fields: the browser one, or a code typed on another device.
   for (sint way = 0_si; way < 2_si; ++way) {
      const sbool device = way == 1_si;

      signing->addChild(ModuleTasks::button(device ? "Sign in with a code"_s : "Sign in with the browser"_s,
                                            Function<void()>([queue, weakLog, weakIssuer, weakClient, weakSecret,
                                                              weakScopes, weakWho, device, clients, tokens, people,
                                                              pending, session, log]() mutable {
            SafePointer<TextField>     at   = weakIssuer.lock();
            SafePointer<TextField>     id   = weakClient.lock();
            SafePointer<PasswordField> key  = weakSecret.lock();
            SafePointer<TextField>     what = weakScopes.lock();

            if (!at || !id || !key || !what) {
               return;
            }
            if (at->text().trim().isEmpty() || id->text().trim().isEmpty()) {
               log->append("OAuth: give the issuer and the client identifier"_s);
               return;
            }
            if (!pending->isEmpty()) {
               log->append("OAuth: a sign-in is still going -- Cancel it first"_s);
               return;
            }
            Attempt attempt = Attempt::create();

            pending->add(attempt);
            signIn(queue, weakLog, at->text().trim(), id->text().trim(), key->text(), wordsOf(what->text()), device,
                   clients, tokens, people, pending, attempt, session, weakWho);
         })));
   }
   signing->addChild(ModuleTasks::button("Cancel"_s, Function<void()>([pending, log]() mutable {
         if (pending->isEmpty()) {
            log->append("OAuth: nothing to cancel"_s);
            return;
         }
         pending.get()[0_si]->cancel();
         pending->clear();
         log->append("OAuth: sign-in cancelled"_s);
      })));
   after->addChild(ModuleTasks::button("Refresh"_s, Function<void()>([queue, weakLog, clients, tokens, people, session,
                                                                      log]() mutable {
         // Named first: MSVC rejects a UDL-indexed member call inside an if in a lambda (C2760).
         const sbool noRefreshToken = tokens->isEmpty() || tokens.get()[0_si].refreshToken().isEmpty();

         if (noRefreshToken) {
            log->append("OAuth: no refresh token -- ask for the offline_access scope where the provider wants it"_s);
            return;
         }
         if (session->mRefresh) {
            log->append("OAuth: a refresh is still going"_s);
            return;
         }
         SafePointer<RefreshOperation> refresh = SafePointer<RefreshOperation>::create();

         session->mRefresh              = refresh;
         const slong revision           = session->mRevision;
         const OAuthClient signedInWith = clients.get()[0_si];
         const TokenResponse held       = tokens.get()[0_si];
         const IdToken person           = people->isEmpty() ? IdToken(null) : people.get()[0_si];

         ModuleTasks::run(queue, weakLog, Function<void()>([queue, weakLog, signedInWith, held, person, tokens,
                                                            session, revision, refresh]() mutable {
            TokenResponse fresh(null);
            String failureMessage(null);

            try {
               // A refreshed ID token must name the same person (OpenID Connect Core 12.2).
               fresh = signedInWith.refresh(held.refreshToken(), person).get();
            } catch (const Throwable& failure) {
               failureMessage = ModuleTasks::reasonOf(failure);
            }
            ModuleTasks::later(queue, Function<void()>([queue, weakLog, tokens, fresh, held, signedInWith, session,
                                                        revision, refresh, failureMessage]() mutable {
               if (refresh->mRevokeRequested) {
                  // The provider may have rotated the old refresh token while Revoke was waiting.
                  revoke(queue, weakLog, signedInWith, fresh.isNull() ? held : fresh);
                  return;
               }
               if (session->mRevision != revision) {
                  return;
               }
               session->mRefresh          = null;
               SafePointer<LogView> shown = weakLog.lock();
               String message;

               if (fresh.isNull()) {
                  message = String::format("Failed: {}"_s, failureMessage);
               } else {
                  tokens->clear();
                  tokens->add(fresh);
                  message = String::format("OAuth: refreshed, the access token now expires at {}"_s, fresh.expiresAt());
               }
               if (shown) {
                  shown->append(message);
               }
            }));
         }));
      })));
   after->addChild(ModuleTasks::button("User info"_s, Function<void()>([queue, weakLog, clients, tokens, people, log]()
                                                                       mutable {
         if (tokens->isEmpty()) {
            log->append("OAuth: sign in first"_s);
            return;
         }
         const OAuthClient signedInWith = clients.get()[0_si];
         const TokenResponse held       = tokens.get()[0_si];
         const IdToken person           = people->isEmpty() ? IdToken(null) : people.get()[0_si];

         ModuleTasks::run(queue, weakLog, Function<void()>([queue, weakLog, signedInWith, held, person]() mutable {
            // Given the signed-in person, an answer about anyone else is refused (OpenID Connect Core 5.3.2).
            const JsonObject info = signedInWith.userInfo(held.accessToken(), person).get();

            ModuleTasks::report(queue, weakLog, String::format("OAuth: user info {}"_s, info));
         }));
      })));
   after->addChild(ModuleTasks::button("Revoke"_s, Function<void()>([queue, weakLog, weakWho, clients, tokens, people,
                                                                     session, log]() mutable {
         if (tokens->isEmpty()) {
            log->append("OAuth: sign in first"_s);
            return;
         }
         const OAuthClient signedInWith        = clients.get()[0_si];
         const TokenResponse held              = tokens.get()[0_si];
         SafePointer<RefreshOperation> refresh = session->mRefresh;

         ++session->mRevision;
         session->mRefresh = null;
         tokens->clear();
         people->clear();
         SafePointer<Label> shown = weakWho.lock();

         if (shown) {
            shown->setText("Nobody is signed in"_s);
         }
         log->append("OAuth: signed out"_s);
         if (refresh) {
            refresh->mRevokeRequested = true;
         } else {
            revoke(queue, weakLog, signedInWith, held);
         }
      })));
   form->addRow("Issuer"_s, issuer);
   form->addRow("Client identifier"_s, client);
   form->addRow("Client secret"_s, secret);
   form->addRow("Scopes"_s, scopes);
   form->addRow("Signed in"_s, who);
   pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
   pane->addChild(form);
   pane->addChild(signing);
   pane->addChild(after);
   pane->addChild(note);
   return(pane);
}

void OAuthPane::signIn(EventQueue queue, WeakPointer<LogView> log, String issuer, String clientId, String secret,
                       Array<String> scopes, sbool device, Clients clients, Tokens tokens, People people,
                       Pending pending, Attempt attempt, Session session, WeakPointer<Label> who) {
   ModuleTasks::report(queue, log, String::format("OAuth: reading {}'s metadata..."_s, issuer));
   ModuleTasks::run(queue, log, Function<void()>([queue, log, issuer, clientId, secret, scopes, device, clients, tokens,
                                                  people, pending, attempt, session, who]() mutable {
         try {
            // Each phase starts on the UI thread, where it cannot race Cancel or a replacement sign-in.
            const OAuthProvider provider = attempt->await(queue, Function<CompletableFuture<OAuthProvider>()>(
                                                             [issuer]() {
               return(OAuthDiscovery::discover(URI(issuer)));
            }));
            OAuthClient asking(provider, clientId);

            if (!secret.isEmpty()) {
               asking = asking.withClientSecret(secret, ClientAuthentication::CLIENT_SECRET_POST);
            }
            DeviceAuthorization code(null);

            if (device) {
               code = attempt->await(queue, Function<CompletableFuture<DeviceAuthorization>()>(
                                        [asking, scopes]() {
                  return(asking.startDeviceAuthorization(scopes));
               }));
            }
            const TokenResponse got = attempt->await(queue, Function<CompletableFuture<TokenResponse>()>(
                                                        [log, asking, scopes, device, code]() {
               SafePointer<LogView> shown = log.lock();

               if (device) {
                  if (shown) {
                     shown->append(String::format("OAuth: on another device, open {} and enter {}"_s,
                                                  code.verificationUri(), code.userCode()));
                  }
                  return(asking.pollDeviceAuthorization(code));
               }
               if (shown) {
                  shown->append("OAuth: sign in in the browser that opened"_s);
               }
               return(asking.authorize(AuthorizationRequest(scopes)));
            }));
            // Trusted only once its signature, issuer, audience, expiry and nonce check out.
            const IdToken person = got.idToken().isEmpty() ? IdToken(null) : attempt->await(queue,
                                                                                            Function<CompletableFuture<IdToken>()>([asking, got]() {
               return(asking.validateIdToken(got));
            }));

            ModuleTasks::later(queue, Function<void()>([log, clients, tokens, people, asking, got, person, who, pending,
                                                        attempt, session]() mutable {
               if (attempt->isCancelled()) {
                  return;
               }
               pending->clear();
               ++session->mRevision;
               session->mRefresh = null;
               clients->clear();
               clients->add(asking);
               tokens->clear();
               tokens->add(got);
               people->clear();
               if (!person.isNull()) {
                  people->add(person);
               }
               SafePointer<Label> shown     = who.lock();
               SafePointer<LogView> logView = log.lock();

               if (shown) {
                  shown->setText(person.isNull() ? "Signed in (no ID token)"_s : describe(person));
               }
               if (logView) {
                  logView->append(String::format("OAuth: signed in{}, the access token expires at {}"_s,
                                                 person.isNull() ? String::EMPTY :
                                                 String::format(" as {}"_s, describe(person)), got.expiresAt()));
               }
            }));
         } catch (const Throwable& failure) {
            const String message = ModuleTasks::reasonOf(failure);

            ModuleTasks::later(queue, Function<void()>([log, pending, attempt, message]() mutable {
               if (!attempt->isCancelled()) {
                  pending->clear();
                  SafePointer<LogView> shown = log.lock();

                  if (shown) {
                     shown->append(String::format("Failed: {}"_s, message));
                  }
               }
            }));
         }
      }));
}

void OAuthPane::revoke(EventQueue queue, WeakPointer<LogView> log, OAuthClient client, TokenResponse tokens) {
   ModuleTasks::run(queue, log, Function<void()>([queue, log, client, tokens]() mutable {
         const sbool refreshable = !tokens.refreshToken().isEmpty();

         // Revoking the refresh token ends the grant and every access token it gave.
         (void)client.revoke(refreshable ? tokens.refreshToken() : tokens.accessToken(),
                             refreshable ? "refresh_token"_s : "access_token"_s).get();
         ModuleTasks::report(queue, log, "OAuth: revoked the signed-out session"_s);
      }));
}

Array<String> OAuthPane::wordsOf(const String& text) {
   const Array<String>  parts = text.trim().split(' ');
   DynamicArray<String> words(parts.length());

   for (sint i = 0_si; i < parts.length(); ++i) {
      if (!parts[i].isEmpty()) {
         words.add(parts[i]);
      }
   }
   return(words.releaseAsArray());
}

String OAuthPane::describe(const IdToken& person) {
   StringBuilder line(person.name().isEmpty() ? person.subject() : person.name());

   if (!person.email().isEmpty()) {
      line.append(String::format(" <{}>"_s, person.email()));
   }
   return(line.toString());
}
} // namespace com::example::ui::controls
