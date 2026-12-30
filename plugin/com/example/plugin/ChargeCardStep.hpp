/*
 * Workflow step the payment plugin contributes in the static-plugin example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_CHARGECARDSTEP_HPP
#define COM_EXAMPLE_PLUGIN_CHARGECARDSTEP_HPP

#include "com/example/plugin/PaymentProvider.hpp"

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/workflow/WorkflowContext.hpp"
#include "com/srishticpp/workflow/WorkflowResult.hpp"
#include "com/srishticpp/workflow/WorkflowStep.hpp"

namespace com::example::plugin {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::workflow::WorkflowContext;
using com::srishticpp::workflow::WorkflowResult;
using com::srishticpp::workflow::WorkflowStep;
/// @endcond

/**
 * @brief The "charge-card" step: charges the run's order through the provider its plugin registered.
 *
 * It reads "orderId" and writes "chargeId". Copies share one state.
 */
class ChargeCardStep final : public WorkflowStep {
public:

   /**
    * @brief Creates the step under the name "charge-card".
    *
    * @param provider the provider every run charges through
    */
   explicit ChargeCardStep(const SafePointer<PaymentProvider>& provider);

   /**
    * @brief Charges the run's order and records the charge identifier.
    *
    * @param context the run context carrying "orderId"
    * @return a completed result
    */
   WorkflowResult execute(WorkflowContext context) override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_CHARGECARDSTEP_HPP
