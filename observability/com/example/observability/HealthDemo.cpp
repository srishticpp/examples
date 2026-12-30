// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti observability: report whether the application is healthy.
//
// A HealthIndicator answers one question about one dependency. The registry
// aggregates them, and the aggregate is deliberately pessimistic: one DOWN
// makes the whole report DOWN, because a service that cannot reach its
// database is not "mostly up".
//
// Details are strings attached to a Health, so a probe can say *why* without
// the caller parsing a log.
#include "com/example/observability/DatabaseIndicator.hpp"
#include "com/example/observability/PaymentGatewayIndicator.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/observability/health/Health.hpp"
#include "com/srishticpp/observability/health/HealthRegistry.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::observability::health;

namespace com::example::observability {

class HealthDemo {
public:
   static void main(sunused const Array<String>& args) {
      HealthRegistry registry;

      registry.registerIndicator("database"_s,
                                 SafePointer<HealthIndicator>(SafePointer<DatabaseIndicator>::create()));

      const Health healthy = registry.checkAll();
      System::out.println("one healthy dependency -> "_s + healthy.toString());

      // Add a failing dependency: the aggregate follows the worst one.
      registry.registerIndicator("payments"_s,
                                 SafePointer<HealthIndicator>(SafePointer<PaymentGatewayIndicator>::create()));

      const Health degraded = registry.checkAll();
      System::out.println("one of them down       -> "_s + degraded.toString());
      System::out.println("indicators             = "_s + registry.size());
   }
};
} // namespace com::example::observability

SRISHTI_MAIN(com::example::observability::HealthDemo)
