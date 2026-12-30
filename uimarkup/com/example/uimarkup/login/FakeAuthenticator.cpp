// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: FakeAuthenticator.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The login example's authenticator.
 */
#include "com/example/uimarkup/login/FakeAuthenticator.hpp"

#include "com/srishticpp/ui/event/EventQueue.hpp"
#include "com/srishticpp/ui/event/ScheduledTask.hpp"

namespace com::example::uimarkup::login {
using com::srishticpp::ui::event::EventQueue;
using com::srishticpp::ui::event::ScheduledTask;

struct FakeAuthenticator::Data {
   Duration      dDelay;
   /// The answer waiting to be given; null-state when none is.
   ScheduledTask dPending { null };

   explicit Data(Duration delay) : dDelay(delay) {
   }
};

FakeAuthenticator::FakeAuthenticator(Duration delay) : mData(SafePointer<Data>::create(delay)) {
}

void FakeAuthenticator::authenticate(const String& userName, const String& password,
                                     Function<void(AuthenticationOutcome)> answer) {
   cancel();
   const AuthenticationOutcome outcome = judge(userName, password);

   mData->dPending = EventQueue::current().schedule(Function<void()>([answer, outcome]() mutable {
         answer.apply(outcome);
      }), mData->dDelay);
}

void FakeAuthenticator::cancel() {
   if (!mData->dPending.isNull()) {
      (void)mData->dPending.cancel();
      mData->dPending = ScheduledTask(null);
   }
}

AuthenticationOutcome FakeAuthenticator::judge(const String& userName, const String& password) {
   const String name = userName.trim().toLowerCase();

   if (name.equals("offline"_s)) {
      return(AuthenticationOutcome::UNAVAILABLE);
   }
   if ((name.equals("ada"_s) && password.equals("lovelace1"_s)) ||
       (name.equals("grace"_s) && password.equals("hopper12"_s))) {
      return(AuthenticationOutcome::ACCEPTED);
   }
   return(AuthenticationOutcome::REJECTED);
}
} // namespace com::example::uimarkup::login
