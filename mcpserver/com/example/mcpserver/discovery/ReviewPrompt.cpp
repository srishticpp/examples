/*
 * Prompt whose language argument the completion example completes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/discovery/ReviewPrompt.hpp"

namespace com::example::mcpserver::discovery {

String ReviewPrompt::getName() const {
   return("code-review"_s);
}

String ReviewPrompt::getDescription() const {
   return("Requests a code review in a given language"_s);
}

ArrayList<McpPromptArgument> ReviewPrompt::getArguments() const {
   ArrayList<McpPromptArgument> arguments;

   arguments.add(McpPromptArgument("language"_s, "Language to review"_s,
                                   true));
   return(arguments);
}

CompletableFuture<McpGetPromptResult> ReviewPrompt::get(const McpRequestContext& context,
                                                        const HashMap<String, String>& arguments) {
   (void)context;
   HashMap<String, String>     supplied = arguments;
   ArrayList<McpPromptMessage> messages;
   messages.add(McpPromptMessage(
                   McpRole::USER,
                   McpTextContent("Review this "_s + supplied.get("language"_s) +
                                  " code."_s)));
   CompletableFuture<McpGetPromptResult> future;
   future.complete(McpGetPromptResult("A review request"_s, messages));
   return(future);
}
} // namespace com::example::mcpserver::discovery
