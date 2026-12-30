/*
 * Handler interceptor that reports route completion, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_COMPLETIONAUDITINTERCEPTOR_HPP
#define COM_EXAMPLE_WEB_COMPLETIONAUDITINTERCEPTOR_HPP

#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/WebResponse.hpp"
#include "com/srishticpp/web/controller/HandlerInterceptor.hpp"
#include "com/srishticpp/web/routing/Route.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::WebResponse;
using com::srishticpp::web::controller::HandlerInterceptor;
using com::srishticpp::web::routing::Route;
/// @endcond

/**
 * @brief An interceptor that prints a line after every route completes, successfully or not.
 */
class CompletionAuditInterceptor final : public HandlerInterceptor {
public:

   /**
    * @brief Prints "Web route completed".
    *
    * @param request the request, unused
    * @param route the matched route, unused
    * @param response the response, or null when the handler threw; unused
    * @param failure the failure, or null when the handler returned; unused
    */
   void afterCompletion(WebRequest request, const Route& route, const WebResponse *response,
                        const Throwable *failure) override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_COMPLETIONAUDITINTERCEPTOR_HPP
