// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti event: one failing listener must not stop the others.
//
// Without an error handler, a listener that throws propagates to the publisher.
// With one, the bus reports the failure to the handler, keeps dispatching to
// the remaining listeners, and counts the failure in the dispatch result.
//
// That is the behaviour an application wants: publishing an event is a
// notification, not a transaction, so one broken subscriber should not be able
// to break the publisher.
#include "com/example/event/ReportingErrorHandler.hpp"
#include "com/example/event/UserRegistered.hpp"

#include "com/srishticpp/event/EventBus.hpp"
#include "com/srishticpp/event/EventDispatchResult.hpp"
#include "com/srishticpp/event/EventSubscription.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::event;
using namespace com::srishticpp::lang;

namespace com::example::event {

class ErrorHandlingDemo {
public:
   static void main(sunused const Array<String>& args) {
      const SafePointer<ReportingErrorHandler> handler =
         SafePointer<ReportingErrorHandler>::create();
      // Braces, not parentheses: `EventBus bus(SafePointer<...>(handler));`
      // would declare a function, not a variable (the most vexing parse).
      EventBus bus{ SafePointer<EventErrorHandler>(handler) };

      // Each handle must outlive the publish: the last one destroyed
      // unregisters its listener.
      const EventSubscription welcome = bus.subscribe<UserRegistered>(
         Function<void(const UserRegistered&)>([](const UserRegistered& event) {
            System::out.println("  welcome email queued for "_s + event.getEmail());
         }));

      // This one is broken.
      const EventSubscription analytics = bus.subscribe<UserRegistered>(
         Function<void(const UserRegistered&)>([](const UserRegistered&) {
            throw IllegalStateException("analytics backend unavailable"_s);
         }));

      const EventSubscription profile = bus.subscribe<UserRegistered>(
         Function<void(const UserRegistered&)>([](const UserRegistered& event) {
            System::out.println("  profile created for "_s + event.getEmail());
         }));

      const EventDispatchResult result =
         bus.publish(UserRegistered("ada@example.com"_s));

      // Two listeners still ran, and the failure is visible rather than lost.
      System::out.println("matched   = "_s + result.getMatchedCount());
      System::out.println("delivered = "_s + result.getDeliveredCount());
      System::out.println("failed    = "_s + result.getFailureCount());
   }
};
} // namespace com::example::event

SRISHTI_MAIN(com::example::event::ErrorHandlingDemo)
