/*
 * Asynchronous handler the async and streaming example routes to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_COMPLETEDASYNCHANDLER_HPP
#define COM_EXAMPLE_WEB_COMPLETEDASYNCHANDLER_HPP

#include "com/srishticpp/concurrent/Future.hpp"
#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/WebResponse.hpp"
#include "com/srishticpp/web/controller/AsyncWebHandler.hpp"

namespace com::example::web {

/// @cond INTERNAL
using com::srishticpp::concurrent::Future;
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::WebResponse;
using com::srishticpp::web::controller::AsyncWebHandler;
/// @endcond

/**
 * @brief An asynchronous handler whose future is already complete when it returns.
 *
 * It answers 202 "completed asynchronously"; a real handler would complete the
 * future from another thread.
 */
class CompletedAsyncHandler final : public AsyncWebHandler {
public:

   /**
    * @brief Returns a completed future holding a 202 response.
    *
    * @param request the request, unused
    * @return a future that is already done
    */
   Future<WebResponse> handleAsync(WebRequest request) override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_COMPLETEDASYNCHANDLER_HPP
