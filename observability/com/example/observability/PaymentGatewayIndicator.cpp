/*
 * Health indicator HealthDemo reports as DOWN.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/observability/PaymentGatewayIndicator.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::observability {

Health PaymentGatewayIndicator::health() const {
   return(Health::down()
          .withDetail("reason"_s, "connect timed out"_s));
}
} // namespace com::example::observability
