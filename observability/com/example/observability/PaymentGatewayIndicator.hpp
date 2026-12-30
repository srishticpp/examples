/*
 * Health indicator HealthDemo reports as DOWN.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_OBSERVABILITY_PAYMENTGATEWAYINDICATOR_HPP
#define COM_EXAMPLE_OBSERVABILITY_PAYMENTGATEWAYINDICATOR_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/observability/health/Health.hpp"
#include "com/srishticpp/observability/health/HealthIndicator.hpp"

namespace com::example::observability {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::observability::health::Health;
using com::srishticpp::observability::health::HealthIndicator;
/// @endcond

/**
 * @brief A dependency that is not fine, and says why.
 *
 * A HealthIndicator answers one question about one dependency; this one
 * always gives the same answer, so the demo's output is deterministic.
 *
 * @since SCPP1.0
 */
class PaymentGatewayIndicator final : public DefaultObject, public HealthIndicator {
public:

   /**
    * @brief Reports this dependency's health.
    *
    * @return the health, with details saying why
    */
   Health health() const override;
};
} // namespace com::example::observability

#endif // COM_EXAMPLE_OBSERVABILITY_PAYMENTGATEWAYINDICATOR_HPP
