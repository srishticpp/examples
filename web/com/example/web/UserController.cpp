/*
 * Typed controller the application features example routes to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/UserController.hpp"

#include "com/example/web/CreateUserJsonWriter.hpp"

#include "com/srishticpp/http/MediaType.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/web/ResponseEntity.hpp"
#include "com/srishticpp/web/WebResponseBuilder.hpp"
#include "com/srishticpp/web/binding/BindingContext.hpp"
#include "com/srishticpp/web/conversion/JsonBodyWriterAdapter.hpp"
#include "com/srishticpp/web/conversion/JsonMessageWriter.hpp"
#include "com/srishticpp/web/conversion/MessageWriter.hpp"
#include "com/srishticpp/web/conversion/ResponseEntityConverter.hpp"

using com::srishticpp::http::MediaType;
using com::srishticpp::json::JsonObject;
using com::srishticpp::web::ResponseEntity;
using com::srishticpp::web::binding::BindingContext;
using com::srishticpp::web::conversion::JsonBodyWriterAdapter;
using com::srishticpp::web::conversion::JsonMessageWriter;
using com::srishticpp::web::conversion::MessageWriter;
using com::srishticpp::web::conversion::ResponseEntityConverter;

namespace com::example::web {

struct UserController::Data {
   ResponseEntityConverter<CreateUserRequest> dWriter;

   Data()
      : dWriter(
         Array<SafePointer<MessageWriter<CreateUserRequest> > >::of(
            SafePointer<MessageWriter<CreateUserRequest> >(
               SafePointer<JsonMessageWriter<CreateUserRequest> >::create(
                  SafePointer<JsonBodyWriterAdapter<CreateUserRequest> >(
                     SafePointer<CreateUserJsonWriter>::create())))),
         MediaType::APPLICATION_JSON()) {
   }
};

UserController::UserController() : mData(SafePointer<Data>::create()) {
}

WebResponse UserController::find(WebRequest request) const {
   const BindingContext context(request);
   const slong          userId = context.path<slong>("userId"_s);
   const String         view   = context.optionalQuery<String>("view"_s).orElse("summary"_s);

   JsonObject body;

   body.put("id"_s, userId);
   body.put("view"_s, view);
   return(WebResponse::builder()
          .header("Content-Type"_s, "application/json"_s)
          .body(body.toJson().getBytes())
          .build());
}

WebResponse UserController::create(const CreateUserRequest& input, WebRequest request) const {
   return(mData->dWriter.convert(ResponseEntity<CreateUserRequest>::of(201_si, input), request));
}
} // namespace com::example::web
