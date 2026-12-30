// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: automatic retries with backoff via RetryPolicy.
//
// A RetryPolicy decides which failures are worth retrying (connect/read
// timeouts, connection drops, selected status codes) and how long to wait
// between attempts using exponential backoff with jitter. Configure it once on
// the client and transient failures are retried transparently up to the limit.
// Java analogy: there is no built-in JDK equivalent; this mirrors common
// resilience libraries.
//
// This example sends to a public endpoint that returns 503, which the policy is
// told to retry, so it needs outbound network access to exercise fully.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"
#include "com/srishticpp/http/client/RetryPolicy.hpp"
#include "com/srishticpp/time/Duration.hpp"

using com::srishticpp::net::URI;
using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::client;
using namespace com::srishticpp::lang;

namespace com::example::httpclient::resilience {

/// Runnable example: automatic retries with backoff via RetryPolicy.
class RetryDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Retry read timeouts and 502/503 responses, backing off 100ms -> up to 2s.
      RetryPolicy policy = RetryPolicy::newBuilder()
                           .retryReadTimeout(true)
                           .retryConnectionFailure(true)
                           .retryStatusCodes(Array<sint>::of(502_si, 503_si))
                           .retryBackoff(Duration::ofMillis(100_sl),
                                         Duration::ofSeconds(2_sl), 2.0_sd)
                           .build();

      System::out.println("retries 503  = "_s + policy.retriesStatusCode(503_si));
      System::out.println("initial delay= "_s + policy.initialRetryDelay().toMillis() +
                          "ms"_s);

      HttpClient client =
         HttpClient::newBuilder().retryPolicy(policy).maxRetries(3_si).build();

      const HttpRequest request =
         HttpRequest::newBuilder(URI::create("https://httpbin.org/status/503"_s))
         .GET()
         .build();

      try {
         const HttpResponse response = client.send(request);
         // After exhausting retries the final (still-failing) response is returned.
         System::out.println("final status = "_s + String::valueOf(response.statusCode()));
      } catch (const Throwable& error) {
         System::out.println("request failed: "_s + error.getMessage());
      }
   }
};
} // namespace com::example::httpclient::resilience

SRISHTI_MAIN(com::example::httpclient::resilience::RetryDemo)
