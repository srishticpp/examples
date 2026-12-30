/*
 * Web filter that prints each request's method, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/MethodAuditFilter.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::web {

WebResponse MethodAuditFilter::filter(WebRequest request, SafePointer<WebFilterChain> chain) {
   System::out.println("Web request method: "_s + request.method().name());
   return(chain->proceed(request));
}
} // namespace com::example::web
