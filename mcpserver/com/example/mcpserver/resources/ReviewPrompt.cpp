/*
 * Prompt template that asks for a code review.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/resources/ReviewPrompt.hpp"

namespace com::example::mcpserver::resources {

String ReviewPrompt::getName() const {
   return("review"_s);
}

String ReviewPrompt::getDescription() const {
   return("Asks the model to review something"_s);
}

ArrayList<McpPromptArgument> ReviewPrompt::getArguments() const {
   ArrayList<McpPromptArgument> arguments;

   arguments.add(McpPromptArgument("topic"_s, "What to review"_s, true));
   return(arguments);
}

CompletableFuture<McpGetPromptResult> ReviewPrompt::get(const McpRequestContext& context,
                                                        const HashMap<String, String>& arguments) {
   (void)context;
   // The handle copy shares state; keySet()/get() need a non-const map.
   HashMap<String, String> supplied = arguments;

   ArrayList<McpPromptMessage> messages;
   messages.add(McpPromptMessage(
                   McpRole::USER,
                   McpTextContent("Please review: "_s + supplied.get("topic"_s))));

   CompletableFuture<McpGetPromptResult> future;
   future.complete(McpGetPromptResult("A review request"_s, messages));
   return(future);
}
} // namespace com::example::mcpserver::resources
