// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti event: publish a typed event and receive it on a subscriber.
//
// An EventBus delivers by EXACT type: a subscription for OrderCreated sees
// OrderCreated and nothing else -- never a base class, never a subclass. That
// makes delivery predictable without a registry of interested parties.
//
// publish() is synchronous: every matching listener has run by the time it
// returns, and the EventDispatchResult says exactly what happened.
#include "com/example/event/OrderCreated.hpp"

#include "com/srishticpp/event/EventBus.hpp"
#include "com/srishticpp/event/EventDispatchResult.hpp"
#include "com/srishticpp/event/EventSubscription.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::event;
using namespace com::srishticpp::lang;

namespace com::example::event {

class PublishSubscribeDemo {
public:
   static void main(sunused const Array<String>& args) {
      EventBus bus;

      // subscribe<E>() names the event type; the listener only ever sees E.
      // The handle is not const: unsubscribe() mutates it.
      EventSubscription subscription = bus.subscribe<OrderCreated>(
         Function<void(const OrderCreated&)>([](const OrderCreated& event) {
            System::out.println("  listener saw order "_s + event.getOrderId());
         }));

      System::out.println("publishing A-100"_s);
      const EventDispatchResult result = bus.publish(OrderCreated("A-100"_s));

      // The result reports the dispatch, so a publisher never has to guess.
      System::out.println("matched   = "_s + result.getMatchedCount());
      System::out.println("delivered = "_s + result.getDeliveredCount());
      System::out.println("failed    = "_s + result.getFailureCount());

      // A subscription is a handle: unsubscribe() detaches the listener, and
      // isActive() reports whether it is still attached.
      System::out.println("active before = "_s + subscription.isActive());
      subscription.unsubscribe();
      System::out.println("active after  = "_s + subscription.isActive());

      // With nothing subscribed the event matches no listener. The bus reports
      // that as a dead event rather than silently dropping it.
      const EventDispatchResult afterUnsubscribe =
         bus.publish(OrderCreated("A-101"_s));
      System::out.println("matched after unsubscribe = "_s +
                          afterUnsubscribe.getMatchedCount());
      System::out.println("dead event published      = "_s +
                          afterUnsubscribe.isDeadEventPublished());
   }
};
} // namespace com::example::event

SRISHTI_MAIN(com::example::event::PublishSubscribeDemo)
