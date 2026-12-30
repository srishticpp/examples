// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Serves one fixed file from disk.
#include "com/example/httpserver/routing/FileHandler.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

using com::srishticpp::io::Files;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::routing {
struct FileHandler::Data {
   File dFile;
};

FileHandler::FileHandler(const File& file) : mData(SafePointer<Data>::create()) {
   mData->dFile = file;
}

void FileHandler::handle(HttpExchange exchange) {
   const Array<subyte> bytes = Files::readAllBytes(mData->dFile);

   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write(bytes);
   exchange.complete();
}
} // namespace com::example::httpserver::routing
