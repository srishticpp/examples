/*
 * Route handler that always fails, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_FAILUREHANDLER_HPP
#define COM_EXAMPLE_WEB_FAILUREHANDLER_HPP

#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/WebResponse.hpp"
#include "com/srishticpp/web/routing/RouteHandler.hpp"

namespace com::example::web {

/// @cond INTERNAL
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::WebResponse;
using com::srishticpp::web::routing::RouteHandler;
/// @endcond

/**
 * @brief The handler of GET /failure: it throws DemoFailure on every request.
 */
class FailureHandler final : public RouteHandler {
public:

   /**
    * @brief Throws DemoFailure.
    *
    * @param request the request, unused
    * @return never returns
    * @throws DemoFailure always
    */
   WebResponse handle(WebRequest request) override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_FAILUREHANDLER_HPP
