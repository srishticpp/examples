// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Replies to every request with one fixed line of text.
#include "com/example/httpserver/routing/TextHandler.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::routing {
struct TextHandler::Data {
   String dBody;
};

TextHandler::TextHandler(const String& body) : mData(SafePointer<Data>::create()) {
   mData->dBody = body;
}

void TextHandler::handle(HttpExchange exchange) {
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write(mData->dBody.getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::routing
