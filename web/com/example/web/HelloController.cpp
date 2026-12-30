/*
 * Typed controller the hello-web example routes to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/HelloController.hpp"

#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/web/WebResponseBuilder.hpp"

using namespace com::srishticpp::lang;

namespace com::example::web {

WebResponse HelloController::hello(WebRequest request) const {
   const String greeting = "Hello, "_s + request.decodedPathParameter("name"_s) + "!"_s;

   return(WebResponse::builder()
          .header("Content-Type"_s, "text/plain; charset=utf-8"_s)
          .body(greeting.getBytes(Charset::UTF_8))
          .build());
}
} // namespace com::example::web
