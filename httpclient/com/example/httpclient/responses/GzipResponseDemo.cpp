// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: request gzip and read the transparently decoded body.
//
// Compression saves bandwidth: the client advertises Accept-Encoding: gzip, the
// server may compress the body, and the client inflates it for you so your code
// always sees plain text -- like receiving a vacuum-packed parcel that unpacks
// itself. autoDecompression(true) enables the transparent inflate step.
//
// This example calls a public endpoint that gzips its reply (httpbin.org/gzip)
// and needs outbound network access. response.isDecoded() reports whether the
// client decompressed the payload.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"

using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
// lang namespace: String, System, Throwable and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpclient::responses {

/// Runnable example: request gzip and read the transparently decoded body.
class GzipResponseDemo {
public:
   static void main(sunused const Array<String>& args) {
      // autoDecompression(true) makes the client inflate gzip/deflate responses.
      HttpClient client = HttpClient::newBuilder()
                          .autoDecompression(true)
                          .build();

      // We also set Accept-Encoding explicitly on the request to advertise gzip.
      const HttpRequest request =
         HttpRequest::newBuilder(URI::create("https://httpbin.org/gzip"_s))
         .acceptEncoding("gzip"_s)
         .GET()
         .build();

      try {
         const HttpResponse response = client.send(request);
         System::out.println("status = "_s + String::valueOf(response.statusCode()));
         System::out.println("decoded = "_s + response.isDecoded());
         System::out.println("decoded length = "_s
                             + String::valueOf(response.decodedBodyLength()));
         System::out.println(response.bodyAsString());
      } catch (const Throwable& error) {
         System::out.println("request failed: "_s + error.getMessage());
      }
   }
};
} // namespace com::example::httpclient::responses

SRISHTI_MAIN(com::example::httpclient::responses::GzipResponseDemo)
