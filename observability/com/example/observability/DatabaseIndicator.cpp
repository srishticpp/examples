/*
 * Health indicator HealthDemo reports as UP.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/observability/DatabaseIndicator.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::observability {

Health DatabaseIndicator::health() const {
   return(Health::up()
          .withDetail("database"_s, "sqlite"_s)
          .withDetail("pool"_s, "4/10"_s));
}
} // namespace com::example::observability
