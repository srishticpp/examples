/*
 * Serves one fixed file from disk.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Serves one fixed file from disk.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_ROUTING_FILEHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_ROUTING_FILEHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"

namespace com::example::httpserver::routing {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::io::File;
using com::srishticpp::lang::DefaultObject;
using com::srishticpp::lang::SafePointer;
/// @endcond

/// Serves a fixed file from disk for StaticFileDemo's GET /file. The file is
/// read on every request, so an edit shows up without a restart.
class FileHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Builds a handler that answers with the bytes of {@code file}.
   explicit FileHandler(const File& file);

   /// Writes the file's bytes as text/plain with status 200.
   void handle(HttpExchange exchange) override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::httpserver::routing

#endif // COM_EXAMPLE_HTTPSERVER_ROUTING_FILEHANDLER_HPP
