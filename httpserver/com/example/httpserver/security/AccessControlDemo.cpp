// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: file-based access control (Basic Auth + roles + URL rules).
//
// accessControl(options) protects paths with HTTP Basic Auth against a users.json of
// Argon2id password hashes and a roles.json of role definitions and URL-pattern rules.
// It is server-level protection (admin pages, private static dirs, /metrics, /config) --
// not an application login system.
//
// This demo generates a random password, hashes it with crypto::PasswordHash (exactly what
// the `srishti-httpctl passwd` tool does), writes a temporary users.json + roles.json protecting
// "/private/**" for role "admin", starts a loopback server, and prints the curl lines. In
// production create the files once with srishti-httpctl and point accessControl(...) at them;
// TLS is required by default (requireTls(false) here only because this demo is loopback).
#include "com/srishticpp/crypto/PasswordHash.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerAccessControlOptions.hpp"
#include "com/srishticpp/util/UUID.hpp"

#include "com/example/httpserver/security/AppHandler.hpp"

using com::srishticpp::crypto::PasswordHash;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::io;
// lang namespace: String, System, SafePointer and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::security {

/// Protects routes with users, roles and password hashes.
class AccessControlDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A random demo password and its Argon2id hash (exactly what `srishti-httpctl passwd hash` writes).
      const String password =
         com::srishticpp::util::UUID::randomUUID().toString().substring(0_si, 12_si);
      const String hash = PasswordHash::hash(password);

      // A new directory of the demo's own, readable by its owner alone and removed below.
      const File   dir       = Files::createTempDirectory("srishti-accesscontrol-demo-"_s);
      const String usersPath = File(dir, "users.json"_s).getPath();
      const String rolesPath = File(dir, "roles.json"_s).getPath();

      Files::writeString(File(usersPath),
                         "{\"realm\":\"Demo\",\"users\":[{\"username\":\"admin\",\"passwordHash\":\""_s + hash +
                         "\",\"roles\":[\"admin\"],\"enabled\":true}]}"_s);
      Files::writeString(File(rolesPath),
                         "{\"roles\":[{\"name\":\"admin\"}],"
                         "\"rules\":[{\"pattern\":\"/private/**\",\"requireRoles\":[\"admin\"]}]}"_s);

      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .accessControl(HttpServerAccessControlOptions()
                        .usersFile(usersPath)
                        .rolesFile(rolesPath)
                        .requireTls(false)) // loopback demo only; production requires TLS
         .handler(SafePointer<HttpHandler>(SafePointer<AppHandler>::create()))
         .build();

      server.start();
      const sint port = server.port();
      System::out.println("listening on port "_s + port);
      System::out.println("password for user 'admin': "_s + password);
      System::out.println("open path (no auth):  curl http://127.0.0.1:"_s + port + "/hello"_s);
      System::out.println("protected (401):      curl -i http://127.0.0.1:"_s + port + "/private/x"_s);
      System::out.formatln(
         "protected (200):      curl -u admin:{} http://127.0.0.1:{}/private/x"_s,
         password, port);

      // A real application would block until shutdown; we stop right away and clean up.
      server.stop();
      Files::deleteDirectoryRecursively(dir);
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::security

SRISHTI_MAIN(com::example::httpserver::security::AccessControlDemo)
