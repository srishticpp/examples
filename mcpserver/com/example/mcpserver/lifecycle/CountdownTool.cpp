/*
 * Long-running tool that reports progress and honours cancellation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/lifecycle/CountdownTool.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

namespace com::example::mcpserver::lifecycle {

struct CountdownTool::Data {
   SafePointer<Thread> dWorker { null };
};

CountdownTool::CountdownTool()
   : mData(SafePointer<Data>::create()) {
}

CountdownTool::~CountdownTool() = default;

String CountdownTool::getName() const {
   return("countdown"_s);
}

String CountdownTool::getDescription() const {
   return("Counts ten slow steps, cooperatively cancellable"_s);
}

JsonObject CountdownTool::getInputSchema() const {
   return(Json::parse(R"({"type":"object"})"_s).asObject());
}

CompletableFuture<McpToolResult> CountdownTool::call(const McpRequestContext& context, const JsonObject& arguments) {
   (void)arguments;
   CompletableFuture<McpToolResult> future;
   McpRequestContext shared = context; // handle copy shares the state

   mData->dWorker = Thread::of([shared, future]() mutable {
         sint step = 0_si;
         for (; step < 10_si; step++) {
            if (shared.isCancelled()) {
               System::out.println("  tool: cancelled at step "_s + step +
                                   ", stopping early"_s);
               break;
            }
            shared.reportProgress(static_cast<sdouble>(step + 1_si), 10.0,
                                  "step "_s + (step + 1_si));
            Thread::sleep(20_sl);
         }
         future.complete(McpToolResult::text("finished "_s + step + " steps"_s));
      }, "countdown-worker"_s);
   mData->dWorker->start();
   return(future); // incomplete: the engine waits, bounded by the timeout
}

void CountdownTool::join() {
   mData->dWorker->join();
}
} // namespace com::example::mcpserver::lifecycle
