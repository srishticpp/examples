// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti event: deliver only the events a listener actually cares about.
//
// A filter runs before the listener. An event the filter rejects is counted as
// filtered, not delivered and not failed -- so "my listener did not run" and
// "my listener threw" stay distinguishable in the dispatch result.
//
// Filtering at subscription time keeps the condition next to the subscription
// instead of as an early return buried inside every listener.
#include "com/example/event/PaymentReceived.hpp"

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

class FilteredSubscriptionDemo {
public:
   static void main(sunused const Array<String>& args) {
      EventBus bus;

      // Both handles are kept: the last EventSubscription destroyed
      // unregisters its listener, so a discarded temporary subscribes nothing.
      // Every payment is audited.
      const EventSubscription audit = bus.subscribe<PaymentReceived>(
         Function<void(const PaymentReceived&)>([](const PaymentReceived& event) {
            System::out.formatln("  audit: {} for {}"_s, event.getOrderId(), event.getAmount());
         }));

      // Only large payments are escalated. The second argument is the filter.
      const EventSubscription escalation = bus.subscribe<PaymentReceived>(
         Function<void(const PaymentReceived&)>([](const PaymentReceived& event) {
            System::out.println("  ESCALATED: "_s + event.getOrderId());
         }),
         Function<sbool(const PaymentReceived&)>([](const PaymentReceived& event) {
            return(event.getAmount() >= 1000_si);
         }));

      report(bus.publish(PaymentReceived("A-100"_s, 250_si)), "small"_s);
      report(bus.publish(PaymentReceived("A-101"_s, 5000_si)), "large"_s);
   }

private:
   static void report(const EventDispatchResult& result, const String& label) {
      System::out.formatln(
         "{}: matched={} delivered={} filtered={}"_s,
         label, result.getMatchedCount(), result.getDeliveredCount(), result.getFilteredCount());
   }
};
} // namespace com::example::event

SRISHTI_MAIN(com::example::event::FilteredSubscriptionDemo)
