// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: serve a file's contents from a handler.
//
// This route reads a file from disk and streams its bytes back as the response
// body -- like a librarian fetching the requested book from a shelf. We read the
// file with Files::readAllBytes and write it via the response; the SDK also
// offers a turn-key static-file mount on the builder (see the note below) when
// you just want to expose a directory.
//
//   HttpServer::newBuilder().staticFiles("/assets"_s, File(rootDir))...
//
// To stay deterministic and offline we create a temp file, register the handler,
// bind an ephemeral port, then stop immediately.
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/example/httpserver/routing/FileHandler.hpp"

using namespace com::srishticpp::http::server;
using namespace com::srishticpp::io;
// lang namespace: String, System, SafePointer, Array, primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::routing {

/// Serves a file from disk on GET /file.
class StaticFileDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Prepare the file the handler will serve.
      // A new file with a name of its own, so nothing that exists is overwritten.
      File served = Files::createTempFile("srishti-static-demo-"_s, ".txt"_s);

      Files::writeString(served, "served from a Srishti file handler\n"_s);

      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .get("/file"_s,
              SafePointer<HttpHandler>(SafePointer<FileHandler>::create(served)))
         .build();

      server.start();
      System::out.println("static file server on port "_s + server.port()
                          + " path /file"_s);
      System::out.println("serving = "_s + served.toString());

      server.stop();
      (void)served.deleteFile();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::routing

SRISHTI_MAIN(com::example::httpserver::routing::StaticFileDemo)
