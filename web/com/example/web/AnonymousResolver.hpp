/*
 * Authentication resolver that never authenticates, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_ANONYMOUSRESOLVER_HPP
#define COM_EXAMPLE_WEB_ANONYMOUSRESOLVER_HPP

#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/security/WebAuthenticationResolver.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::auth::Authentication;
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::security::WebAuthenticationResolver;
/// @endcond

/**
 * @brief Resolves every request as anonymous, so a role-protected route such as /admin is refused.
 */
class AnonymousResolver final : public WebAuthenticationResolver {
public:

   /**
    * @brief Returns no authentication.
    *
    * @param request the request, unused
    * @return an empty Optional
    */
   Optional<Authentication> resolve(const WebRequest& request) const override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_ANONYMOUSRESOLVER_HPP
