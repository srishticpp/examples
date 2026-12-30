/*
 * Maps the application features example's failure to RFC 9457 problem details.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_DEMOFAILUREMAPPER_HPP
#define COM_EXAMPLE_WEB_DEMOFAILUREMAPPER_HPP

#include "com/example/web/DemoFailure.hpp"

#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/exception/ErrorResponse.hpp"
#include "com/srishticpp/web/exception/WebExceptionMapper.hpp"

namespace com::example::web {

/// @cond INTERNAL
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::exception::ErrorResponse;
using com::srishticpp::web::exception::WebExceptionMapper;
/// @endcond

/**
 * @brief Turns a DemoFailure into a 422 problem-details response naming the request path.
 */
class DemoFailureMapper final : public WebExceptionMapper<DemoFailure> {
public:

   /**
    * @brief Builds the problem response for the failure.
    *
    * @param failure the failure, unused beyond its type
    * @param request the request that failed
    * @return a 422 "Example Failure" problem response
    */
   ErrorResponse map(const DemoFailure& failure, const WebRequest& request) const override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_DEMOFAILUREMAPPER_HPP
