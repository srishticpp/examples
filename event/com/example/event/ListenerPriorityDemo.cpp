// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti event: control the order listeners run in for one event type.
//
// Priority orders listeners for a SINGLE event type. It is not a guarantee
// across different event types, and it never decides whether a listener runs
// at all -- exact type matching and the filter decide that.
//
// Use it when one listener must observe the event before another, for example
// to record an audit entry before a listener is allowed to mutate state.
#include "com/example/event/ConfigurationChanged.hpp"

#include "com/srishticpp/event/EventBus.hpp"
#include "com/srishticpp/event/EventSubscription.hpp"
#include "com/srishticpp/event/ListenerPriority.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::event;
using namespace com::srishticpp::lang;

namespace com::example::event {

class ListenerPriorityDemo {
public:
   static void main(sunused const Array<String>& args) {
      EventBus bus;

      // Registered out of order on purpose -- priority, not registration
      // order, decides who runs first.
      //
      // The handles are kept in scope: destroying the last EventSubscription
      // for a listener unregisters it immediately, so letting them go would
      // leave nothing subscribed by the time we publish.
      const EventSubscription normal =
         subscribe(bus, "normal  (NORMAL)"_s, ListenerPriority::NORMAL);
      const EventSubscription cleanup =
         subscribe(bus, "cleanup (LOWEST)"_s, ListenerPriority::LOWEST);
      const EventSubscription audit =
         subscribe(bus, "audit   (HIGHEST)"_s, ListenerPriority::HIGHEST);
      const EventSubscription cache =
         subscribe(bus, "cache   (HIGH)"_s, ListenerPriority::HIGH);

      System::out.println("publishing; expect HIGHEST, HIGH, NORMAL, LOWEST:"_s);
      bus.publish(ConfigurationChanged("log.level"_s));
   }

private:
   static EventSubscription subscribe(EventBus& bus, const String& label,
                                      ListenerPriority priority) {
      return(bus.subscribe<ConfigurationChanged>(
                Function<void(const ConfigurationChanged&)>(
                   [label](const ConfigurationChanged& event) {
            System::out.formatln("  {} <- {}"_s, label, event.getKey());
         }),
                priority));
   }
};
} // namespace com::example::event

SRISHTI_MAIN(com::example::event::ListenerPriorityDemo)
