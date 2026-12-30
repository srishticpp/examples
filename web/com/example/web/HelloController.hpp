/*
 * Typed controller the hello-web example routes to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_HELLOCONTROLLER_HPP
#define COM_EXAMPLE_WEB_HELLOCONTROLLER_HPP

#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/WebResponse.hpp"

namespace com::example::web {

/// @cond INTERNAL
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::WebResponse;
/// @endcond

/**
 * @brief A controller with one typed handler method, registered by member pointer.
 *
 * It holds no state, so one instance serves every request.
 */
class HelloController final {
public:

   /**
    * @brief Answers "Hello, <name>!" as UTF-8 text for the route's {name} parameter.
    *
    * @param request the request whose decoded {name} path parameter is greeted
    * @return a text/plain response
    */
   WebResponse hello(WebRequest request) const;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_HELLOCONTROLLER_HPP
