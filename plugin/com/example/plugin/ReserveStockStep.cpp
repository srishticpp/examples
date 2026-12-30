/*
 * Workflow step the inventory plugin contributes in the static-plugin example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/ReserveStockStep.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::plugin {

ReserveStockStep::ReserveStockStep() : WorkflowStep("reserve-stock"_s) {
}

WorkflowResult ReserveStockStep::execute(WorkflowContext context) {
   context.putString("reservationId"_s, "res-"_s + context.getString("orderId"_s, String::EMPTY));
   return(WorkflowResult::completed(this->getName()));
}
} // namespace com::example::plugin
