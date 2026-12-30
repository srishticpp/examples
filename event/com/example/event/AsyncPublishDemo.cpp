// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti event: publish without blocking the calling thread.
//
// publishAsync() hands the dispatch to an Executor the CALLER owns and returns
// a Future for the same EventDispatchResult publish() returns. Ownership is the
// point: the bus never shuts the executor down, so an application that shares
// one pool across subsystems stays in control of its lifetime.
#include "com/example/event/ReportRequested.hpp"

#include "com/srishticpp/concurrent/Executors.hpp"
#include "com/srishticpp/concurrent/ThreadPoolExecutor.hpp"
#include "com/srishticpp/event/EventBus.hpp"
#include "com/srishticpp/event/EventDispatchResult.hpp"
#include "com/srishticpp/event/EventSubscription.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::event;
using namespace com::srishticpp::lang;

namespace com::example::event {

class AsyncPublishDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<ThreadPoolExecutor> pool = Executors::newSingleThreadExecutor();
      EventBus bus(pool);

      // Hold the handle: destroying the last EventSubscription unregisters the
      // listener immediately, so a discarded temporary means nothing is
      // subscribed by the time the event is published.
      const EventSubscription subscription = bus.subscribe<ReportRequested>(
         Function<void(const ReportRequested&)>([](const ReportRequested& event) {
            System::out.println("  building report "_s + event.getName());
         }));

      System::out.println("publishing asynchronously"_s);
      const EventDispatchResult result =
         bus.publishAsync(ReportRequested("quarterly"_s)).get();
      System::out.println("delivered = "_s + result.getDeliveredCount());

      // The bus shares the pool but never shuts it down: the caller does.
      pool->shutdown();
   }
};
} // namespace com::example::event

SRISHTI_MAIN(com::example::event::AsyncPublishDemo)
