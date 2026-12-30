/*
 * Validates the application features example's request body.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/CreateUserValidator.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/validate/StringValidator.hpp"
#include "com/srishticpp/web/binding/BindingSource.hpp"

using com::srishticpp::validate::StringValidator;
using com::srishticpp::web::binding::BindingSource;

namespace com::example::web {

Array<BindingError> CreateUserValidator::validate(const CreateUserRequest& value) const {
   if (!StringValidator::isNotBlank(value.getName())) {
      return(Array<BindingError>::of(
                BindingError(BindingSource::BODY, "name"_s, "blank"_s, "Name must not be blank"_s)));
   }
   return(Array<BindingError>());
}
} // namespace com::example::web
