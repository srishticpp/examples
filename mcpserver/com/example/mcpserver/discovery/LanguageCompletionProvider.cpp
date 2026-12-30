/*
 * Completion provider that suggests programming languages for a prompt argument.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/discovery/LanguageCompletionProvider.hpp"

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::collection;

namespace com::example::mcpserver::discovery {

CompletableFuture<McpCompletionResult> LanguageCompletionProvider::complete(const McpRequestContext& context,
                                                                            const McpCompletionReference& reference,
                                                                            const McpCompletionArgument& argument) {
   (void)context;
   (void)reference;
   ArrayList<String> catalogue;
   catalogue.add("c"_s);
   catalogue.add("c++"_s);
   catalogue.add("c#"_s);
   catalogue.add("java"_s);
   catalogue.add("javascript"_s);

   ArrayList<String> matches;
   for (sint index = 0_si; index < catalogue.size(); index++) {
      if (catalogue.get(index).startsWith(argument.getValue())) {
         matches.add(catalogue.get(index));
      }
   }

   CompletableFuture<McpCompletionResult> future;
   future.complete(McpCompletionResult(matches, matches.size(), false));
   return(future);
}
} // namespace com::example::mcpserver::discovery
