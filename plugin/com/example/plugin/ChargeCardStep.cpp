/*
 * Workflow step the payment plugin contributes in the static-plugin example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/ChargeCardStep.hpp"

#include "com/srishticpp/lang/String.hpp"

namespace com::example::plugin {

struct ChargeCardStep::Data {
   SafePointer<PaymentProvider> dProvider;
};

ChargeCardStep::ChargeCardStep(const SafePointer<PaymentProvider>& provider)
   : WorkflowStep("charge-card"_s), mData(SafePointer<Data>::create()) {
   mData->dProvider = provider;
}

WorkflowResult ChargeCardStep::execute(WorkflowContext context) {
   const String orderId = context.getString("orderId"_s, String::EMPTY);

   context.putString("chargeId"_s, mData->dProvider->charge(orderId));
   return(WorkflowResult::completed(this->getName()));
}
} // namespace com::example::plugin
