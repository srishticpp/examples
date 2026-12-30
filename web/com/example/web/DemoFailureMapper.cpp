/*
 * Maps the application features example's failure to RFC 9457 problem details.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/DemoFailureMapper.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/web/exception/ProblemDetails.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::web::exception::ProblemDetails;

namespace com::example::web {

ErrorResponse DemoFailureMapper::map(sunused const DemoFailure& failure, const WebRequest& request) const {
   return(ErrorResponse(ProblemDetails(
                           "urn:example:web:failure"_s,
                           "Example Failure"_s,
                           422_si,
                           "The example request was rejected"_s,
                           request.path())));
}
} // namespace com::example::web
