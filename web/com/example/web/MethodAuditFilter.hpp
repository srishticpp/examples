/*
 * Web filter that prints each request's method, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_METHODAUDITFILTER_HPP
#define COM_EXAMPLE_WEB_METHODAUDITFILTER_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/WebResponse.hpp"
#include "com/srishticpp/web/filter/WebFilter.hpp"
#include "com/srishticpp/web/filter/WebFilterChain.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::WebResponse;
using com::srishticpp::web::filter::WebFilter;
using com::srishticpp::web::filter::WebFilterChain;
/// @endcond

/**
 * @brief A filter that prints the request method and passes the request on unchanged.
 */
class MethodAuditFilter final : public WebFilter {
public:

   /**
    * @brief Prints "Web request method: <method>" and proceeds down the chain.
    *
    * @param request the incoming request
    * @param chain the rest of the filter chain
    * @return the response the chain produced
    */
   WebResponse filter(WebRequest request, SafePointer<WebFilterChain> chain) override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_METHODAUDITFILTER_HPP
