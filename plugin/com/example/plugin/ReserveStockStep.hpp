/*
 * Workflow step the inventory plugin contributes in the static-plugin example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_RESERVESTOCKSTEP_HPP
#define COM_EXAMPLE_PLUGIN_RESERVESTOCKSTEP_HPP

#include "com/srishticpp/workflow/WorkflowContext.hpp"
#include "com/srishticpp/workflow/WorkflowResult.hpp"
#include "com/srishticpp/workflow/WorkflowStep.hpp"

namespace com::example::plugin {

/// @cond INTERNAL
using com::srishticpp::workflow::WorkflowContext;
using com::srishticpp::workflow::WorkflowResult;
using com::srishticpp::workflow::WorkflowStep;
/// @endcond

/**
 * @brief The "reserve-stock" step: reserves stock for the order in the run context.
 *
 * It reads "orderId" and writes "reservationId" ("res-" followed by the order id).
 */
class ReserveStockStep final : public WorkflowStep {
public:

   /**
    * @brief Creates the step under the name "reserve-stock".
    */
   ReserveStockStep();

   /**
    * @brief Records a reservation for the run's order.
    *
    * @param context the run context carrying "orderId"
    * @return a completed result
    */
   WorkflowResult execute(WorkflowContext context) override;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_RESERVESTOCKSTEP_HPP
