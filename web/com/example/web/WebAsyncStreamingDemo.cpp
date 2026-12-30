// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Web: Future-based handling and incremental file responses.
#include "com/example/web/CompletedAsyncHandler.hpp"
#include "com/example/web/FileDownloadHandler.hpp"

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/web/application/WebApplication.hpp"
#include "com/srishticpp/web/controller/BlockingAsyncWebHandlerAdapter.hpp"
#include "com/srishticpp/web/routing/RouteRegistry.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using com::srishticpp::http::server::HttpServer;
using namespace com::srishticpp::web;
using namespace com::srishticpp::web::application;
using namespace com::srishticpp::web::controller;
using namespace com::srishticpp::web::routing;

namespace com::example::web {

/// Registers an asynchronous route and a streamed file download, starts on an ephemeral port and stops.
class WebAsyncStreamingDemo {
public:
   static void main(sunused const Array<String>& args) {
      const File file =
         File::createTempFile(
            "srishti-web-download"_s,
            ".txt"_s);

      Files::writeString(
         file,
         "streamed by the Srishti web example\n"_s);

      RouteRegistry routes;
      routes.get(
         "/async"_s,
         SafePointer<BlockingAsyncWebHandlerAdapter>::create(
            SafePointer<AsyncWebHandler>(
               SafePointer<CompletedAsyncHandler>::create())));
      routes.get(
         "/download"_s,
         SafePointer<FileDownloadHandler>::create(file));

      WebApplication application =
         WebApplication::builder()
         .server(HttpServer::newBuilder().port(0_si))
         .routes(routes)
         .build();

      application.start();
      System::out.println(
         "Async and streaming demo listening on port "_s +
         application.port());
      application.stop();
      file.deleteFile();
   }
};
} // namespace com::example::web

SRISHTI_MAIN(com::example::web::WebAsyncStreamingDemo)
