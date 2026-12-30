// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: configure timeouts and handle a timeout failure.
//
// Timeouts bound how long a request may take. The client builder sets a
// connectTimeout (TCP/TLS handshake budget) and a readTimeout (response budget);
// a per-request .timeout(...) bounds the whole exchange. When the budget is
// exceeded the client throws HttpTimeoutException (a subclass of HttpException /
// Throwable), which we catch and report. Think of it as an egg timer for I/O.
//
// This example points at a deliberately slow/unroutable address with a tiny
// timeout so the timeout path is exercised; it needs outbound network access.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"
#include "com/srishticpp/http/client/HttpTimeoutException.hpp"
#include "com/srishticpp/time/Duration.hpp"

using com::srishticpp::net::URI;
using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::client;
// lang namespace: String, System, Throwable and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpclient::resilience {

/// Runnable example: configure timeouts and handle a timeout failure.
class TimeoutDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Very small connect/read budgets so the request cannot realistically finish.
      HttpClient client = HttpClient::newBuilder()
                          .connectTimeout(Duration::ofMillis(100_sl))
                          .readTimeout(Duration::ofMillis(100_sl))
                          .build();

      // 10.255.255.1 is non-routable on most networks, forcing a connect timeout.
      // A per-request timeout caps the whole exchange as well.
      const HttpRequest request =
         HttpRequest::newBuilder(URI::create("http://10.255.255.1/"_s))
         .timeout(Duration::ofMillis(200_sl))
         .GET()
         .build();

      try {
         const HttpResponse response = client.send(request);
         System::out.println("unexpected success, status = "_s
                             + String::valueOf(response.statusCode()));
      } catch (const HttpTimeoutException& error) {
         System::out.println("request timed out: "_s + error.getMessage());
      } catch (const Throwable& error) {
         System::out.println("request failed: "_s + error.getMessage());
      }
   }
};
} // namespace com::example::httpclient::resilience

SRISHTI_MAIN(com::example::httpclient::resilience::TimeoutDemo)
