// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Web: explicit binding, validation, JSON, security, and extensions.
#include "com/example/web/AdminHandler.hpp"
#include "com/example/web/AnonymousResolver.hpp"
#include "com/example/web/CompletionAuditInterceptor.hpp"
#include "com/example/web/CreateUserJsonAdapter.hpp"
#include "com/example/web/CreateUserRequest.hpp"
#include "com/example/web/CreateUserValidator.hpp"
#include "com/example/web/DemoFailure.hpp"
#include "com/example/web/DemoFailureMapper.hpp"
#include "com/example/web/FailureHandler.hpp"
#include "com/example/web/MethodAuditFilter.hpp"
#include "com/example/web/UserController.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/web/application/WebApplication.hpp"
#include "com/srishticpp/web/binding/ValidatedRequestBinder.hpp"
#include "com/srishticpp/web/conversion/JsonRequestBinder.hpp"
#include "com/srishticpp/web/exception/ExceptionMapperRegistry.hpp"
#include "com/srishticpp/web/routing/RouteRegistry.hpp"
#include "com/srishticpp/web/security/AuthenticationWebFilter.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::http::server::HttpServer;
using namespace com::srishticpp::web;
using namespace com::srishticpp::web::application;
using namespace com::srishticpp::web::binding;
using namespace com::srishticpp::web::conversion;
using namespace com::srishticpp::web::exception;
using namespace com::srishticpp::web::routing;
using namespace com::srishticpp::web::security;

namespace com::example::web {

/**
 * Assembles a web application from explicit parts: typed routes with bound and
 * validated bodies, an exception mapper, a role-protected route, an
 * authentication filter, an audit filter and an interceptor.
 */
class WebApplicationFeaturesDemo {
public:
   static void main(sunused const Array<String>& args) {
      const SafePointer<UserController> controller =
         SafePointer<UserController>::create();
      RouteRegistry routes;

      routes.get(
         "/users/{userId}"_s,
         controller,
         &UserController::find);
      routes.post(
         "/users"_s,
         controller,
         createUserBinder(),
         &UserController::create);
      routes.get(
         "/failure"_s,
         SafePointer<FailureHandler>::create());
      routes.route(
         Route::get("/admin"_s)
         .handler(
            SafePointer<RouteHandler>(
               SafePointer<AdminHandler>::create()))
         .operationName("AdminController.index"_s)
         .requireRole("ADMIN"_s));

      ExceptionMapperRegistry mappers;
      mappers.add<DemoFailure>(
         SafePointer<DemoFailureMapper>::create());

      WebApplication application =
         WebApplication::builder()
         .server(HttpServer::newBuilder().port(0_si))
         .routes(routes)
         .exceptionMappers(mappers)
         .filter(
            SafePointer<AuthenticationWebFilter>::create(
               SafePointer<WebAuthenticationResolver>(
                  SafePointer<AnonymousResolver>::create())),
            -100_si)
         .filter(SafePointer<MethodAuditFilter>::create())
         .interceptor(
            SafePointer<CompletionAuditInterceptor>::create())
         .build();

      application.start();
      System::out.println(
         "Web feature demo listening on port "_s +
         application.port());
      application.stop();
   }

private:
   /// Binds the body from JSON through CreateUserJsonAdapter, then validates it with CreateUserValidator.
   static SafePointer<RequestBinder<CreateUserRequest> > createUserBinder() {
      const SafePointer<RequestBinder<CreateUserRequest> > jsonBinder(
         SafePointer<JsonRequestBinder<CreateUserRequest> >::create(
            SafePointer<JsonBodyAdapter<CreateUserRequest> >(
               SafePointer<CreateUserJsonAdapter>::create())));

      return(SafePointer<RequestBinder<CreateUserRequest> >(
                SafePointer<ValidatedRequestBinder<CreateUserRequest> >::create(
                   jsonBinder,
                   SafePointer<RequestValidator<CreateUserRequest> >(
                      SafePointer<CreateUserValidator>::create()))));
   }
};
} // namespace com::example::web

SRISHTI_MAIN(com::example::web::WebApplicationFeaturesDemo)
