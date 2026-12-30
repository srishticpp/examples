/*
 * Shared response-shaping helpers for the minimal server handlers.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSEWRITER_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSEWRITER_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/http/server/HttpExchange.hpp"

namespace com::example::httpserver::minimal {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
// lang namespace: String and the primitive aliases (sint, ...).
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Shared response-shaping helpers the minimal server handlers use.
 *
 * A Java-style utility class: only static methods, never instantiated. Keeping
 * response shaping here lets each handler stay a single line of intent. Every
 * write method sets the status and content type, writes the body as UTF-8, and
 * completes the exchange, so nothing may be written to the exchange afterwards.
 * The class holds no state and is safe to call from any thread.
 *
 * @par Usage
 * @code
 * void handle(HttpExchange exchange) override {
 *    ResponseWriter::writeJson(exchange, 200_si,
 *                              "{\"echo\":\""_s + ResponseWriter::jsonEscape("a\"b"_s) + "\"}"_s);
 *    // body: {"echo":"a\"b"}
 * }
 * @endcode
 *
 * @since SCPP1.0
 */
class ResponseWriter final {
public:

   /**
    * @brief Writes a text/plain response and completes the exchange.
    *
    * @param exchange the exchange to answer
    * @param status the HTTP status code
    * @param body the response text, written as UTF-8
    *
    * @par Usage
    * @code
    * ResponseWriter::writeText(exchange, 200_si, "ok\n"_s);   // 200 text/plain "ok"
    * @endcode
    */
   static void writeText(HttpExchange exchange, sint status, const String& body);

   /**
    * @brief Writes an application/json response and completes the exchange.
    *
    * @param exchange the exchange to answer
    * @param status the HTTP status code
    * @param json an already valid JSON document; it is written unchanged
    *
    * @par Usage
    * @code
    * ResponseWriter::writeJson(exchange, 404_si, "{\"error\":\"missing\"}"_s);   // 404 application/json
    * @endcode
    */
   static void writeJson(HttpExchange exchange, sint status, const String& json);

   /**
    * @brief Escapes text for embedding as a JSON string value.
    *
    * Escapes backslash, double quote, newline, carriage return and tab -- enough
    * for the /api/echo demo; a real application would use the json module.
    *
    * @param raw the text to escape
    * @return the escaped text, without surrounding quotes
    *
    * @par Usage
    * @code
    * ResponseWriter::jsonEscape("say \"hi\"\n"_s);   // say \"hi\"\n
    * @endcode
    */
   static String jsonEscape(const String& raw);

private:
   ResponseWriter() = delete;  // utility class -- not instantiable
};
}  // namespace com::example::httpserver::minimal

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_RESPONSEWRITER_HPP
