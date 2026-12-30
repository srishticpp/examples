/*
 * Asynchronous handler the async and streaming example routes to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/CompletedAsyncHandler.hpp"

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/web/WebResponseBuilder.hpp"

using com::srishticpp::concurrent::CompletableFuture;
using namespace com::srishticpp::lang;

namespace com::example::web {

Future<WebResponse> CompletedAsyncHandler::handleAsync(sunused WebRequest request) {
   CompletableFuture<WebResponse> result;

   result.complete(
      WebResponse::builder()
      .status(202_si)
      .body("completed asynchronously"_s.getBytes())
      .build());
   return(result);
}
} // namespace com::example::web
