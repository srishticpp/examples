/*
 * Validates the application features example's request body.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_CREATEUSERVALIDATOR_HPP
#define COM_EXAMPLE_WEB_CREATEUSERVALIDATOR_HPP

#include "com/example/web/CreateUserRequest.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/web/binding/BindingError.hpp"
#include "com/srishticpp/web/binding/RequestValidator.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::web::binding::BindingError;
using com::srishticpp::web::binding::RequestValidator;
/// @endcond

/**
 * @brief Rejects a CreateUserRequest whose name is blank.
 *
 * A rejection is reported as a binding error on the body's "name" field, which
 * the framework turns into a 400 response before the controller runs.
 */
class CreateUserValidator final : public RequestValidator<CreateUserRequest> {
public:

   /**
    * @brief Returns the request's binding errors.
    *
    * @param value the bound request
    * @return one "blank" error when the name is blank, otherwise none
    */
   Array<BindingError> validate(const CreateUserRequest& value) const override;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_CREATEUSERVALIDATOR_HPP
