/*
 * Sampling handler that answers a server's model request deterministically.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpclient/DemoSamplingHandler.hpp"

#include "com/srishticpp/lang/String.hpp"

namespace com::example::mcpclient {

McpCreateMessageResult DemoSamplingHandler::createMessage(const McpCreateMessageRequest& request) {
   String prompt = request.getMessages().get(0_si).getContent().getText();
   McpCreateMessageResult result(
      McpRole::ASSISTANT,
      McpTextContent("(demo model) you asked: "_s + prompt),
      "demo-model-1"_s);

   result.setStopReason("endTurn"_s);
   return(result);
}
} // namespace com::example::mcpclient
