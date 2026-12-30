// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti observability: count, gauge, and time what your application does.
//
// A MeterRegistry is a name-to-meter map. Asking for the same name twice gives
// you the SAME meter, so you never have to pass a Counter around: any code that
// knows the registry and the name can record to it.
//
// Tags turn one metric into many dimensions -- requests{method=GET} and
// requests{method=POST} are separate meters under one name -- which is what
// lets a dashboard slice without the application pre-computing every split.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/observability/metrics/Counter.hpp"
#include "com/srishticpp/observability/metrics/Gauge.hpp"
#include "com/srishticpp/observability/metrics/MeterRegistry.hpp"
#include "com/srishticpp/observability/metrics/Tag.hpp"
#include "com/srishticpp/observability/metrics/Tags.hpp"
#include "com/srishticpp/observability/metrics/Timer.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::observability::metrics;
using namespace com::srishticpp::time;

namespace com::example::observability {

class MetricsDemo {
public:
   static void main(sunused const Array<String>& args) {
      MeterRegistry registry;

      // --- counters: things that only ever go up -------------------------
      Counter requests = registry.counter("requests"_s);

      requests.increment();
      requests.increment(2.0_sd);
      // Same name, same meter -- no need to hold on to the handle above.
      System::out.println("requests        = "_s + registry.counter("requests"_s).count());

      // --- gauges: a value that goes up and down --------------------------
      Gauge active = registry.gauge("connections.active"_s);
      active.set(7.0_sd);
      System::out.println("active          = "_s + active.value());

      // --- timers: how long, how often ------------------------------------
      Timer latency = registry.timer("request.latency"_s);
      latency.record(Duration::ofMillis(12_sl));
      latency.record(Duration::ofMillis(30_sl));
      System::out.println("latency count   = "_s + latency.count());

      // --- tags: one name, several dimensions ------------------------------
      const Tags get  = Tags(Array<Tag>::of(Tag("method"_s, "GET"_s)));
      const Tags post = Tags(Array<Tag>::of(Tag("method"_s, "POST"_s)));
      registry.counter("http.requests"_s, get).increment();
      registry.counter("http.requests"_s, get).increment();
      registry.counter("http.requests"_s, post).increment();

      System::out.println("http GET        = "_s +
                          registry.counter("http.requests"_s, get).count());
      System::out.println("http POST       = "_s +
                          registry.counter("http.requests"_s, post).count());
      System::out.println("distinct meters = "_s + registry.size());
   }
};
} // namespace com::example::observability

SRISHTI_MAIN(com::example::observability::MetricsDemo)
