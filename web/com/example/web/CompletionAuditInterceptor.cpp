/*
 * Handler interceptor that reports route completion, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/CompletionAuditInterceptor.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::web {

void CompletionAuditInterceptor::afterCompletion(sunused WebRequest request, sunused const Route& route,
                                                 sunused const WebResponse *response,
                                                 sunused const Throwable *failure) {
   System::out.println("Web route completed"_s);
}
} // namespace com::example::web
