// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: caching responses to avoid repeat round-trips.
//
// Enable response caching with an in-memory store and the client honours the
// origin's Cache-Control headers: a cacheable response is stored on the first
// request and served locally on the next, turning a network round-trip into a
// memory lookup. The client exposes hit/miss counters so you can see it working.
// Java analogy: java.net.ResponseCache.
//
// This example requests the same cacheable URL twice, so it needs outbound
// network access to populate the cache on the first call.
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
using namespace com::srishticpp::lang;

namespace com::example::httpclient::caching {

/// Runnable example: caching responses to avoid repeat round-trips.
class CacheDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Turn on caching with an in-memory store holding up to 64 responses.
      HttpClient client = HttpClient::newBuilder()
                          .responseCaching(true)
                          .memoryCache(64_si)
                          .build();

      // /cache/60 advertises Cache-Control: max-age=60, so it is cacheable.
      const HttpRequest request =
         HttpRequest::newBuilder(URI::create("https://httpbin.org/cache/60"_s))
         .GET()
         .build();

      try {
         const HttpResponse first  = client.send(request); // miss -> stored
         const HttpResponse second = client.send(request); // served from cache
         System::out.println("first status  = "_s + String::valueOf(first.statusCode()));
         System::out.println("second status = "_s + String::valueOf(second.statusCode()));
         System::out.println("cache hits    = "_s + client.responseCacheHitCount());
         System::out.println("cache misses  = "_s + client.responseCacheMissCount());
      } catch (const Throwable& error) {
         System::out.println("request failed: "_s + error.getMessage());
      }
   }
};
} // namespace com::example::httpclient::caching

SRISHTI_MAIN(com::example::httpclient::caching::CacheDemo)
