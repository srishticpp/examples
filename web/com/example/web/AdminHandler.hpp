/*
 * Role-protected route handler in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_ADMINHANDLER_HPP
#define COM_EXAMPLE_WEB_ADMINHANDLER_HPP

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
 * @brief The handler of GET /admin, reached only by a caller with the ADMIN role.
 */
class AdminHandler final : public RouteHandler {
public:

   /**
    * @brief Answers 204 No Content.
    *
    * @param request the request, unused
    * @return an empty response
    */
   WebResponse handle(WebRequest request) override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_ADMINHANDLER_HPP
