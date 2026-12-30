/*
 * Exception the application features example maps to a problem response.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_DEMOFAILURE_HPP
#define COM_EXAMPLE_WEB_DEMOFAILURE_HPP

#include "com/srishticpp/web/exception/WebException.hpp"

namespace com::example::web {

/// @cond INTERNAL
using com::srishticpp::web::exception::WebException;
/// @endcond

/**
 * @brief The failure GET /failure throws, which DemoFailureMapper turns into a 422 problem response.
 */
class DemoFailure final : public WebException {
public:

   /**
    * @brief Creates the failure with the message "demo failure".
    */
   DemoFailure();
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_DEMOFAILURE_HPP
