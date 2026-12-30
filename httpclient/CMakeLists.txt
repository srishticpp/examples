# com::srishticpp::httpclient -- outgoing HTTP/HTTPS/HTTP2/HTTP3 requests.
# These demos need a reachable server, so they are illustrative and are compiled
# but not executed by run-smoke.sh.
# Sources sit in their package tree, com/example/httpclient/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(HttpClientGetDemo          com/example/httpclient/requests/GetDemo.cpp)
srishti_example(HttpClientPostJsonDemo     com/example/httpclient/requests/PostJsonDemo.cpp)
srishti_example(HttpClientRedirectDemo     com/example/httpclient/requests/RedirectDemo.cpp)
srishti_example(HttpClientGzipResponseDemo com/example/httpclient/responses/GzipResponseDemo.cpp)
srishti_example(HttpClientBasicAuthDemo    com/example/httpclient/authentication/BasicAuthDemo.cpp)
srishti_example(HttpClientCookieDemo       com/example/httpclient/cookies/CookieDemo.cpp)
srishti_example(HttpClientTimeoutDemo      com/example/httpclient/resilience/TimeoutDemo.cpp)
srishti_example(HttpClientRetryDemo        com/example/httpclient/resilience/RetryDemo.cpp)
srishti_example(HttpClientCacheDemo        com/example/httpclient/caching/CacheDemo.cpp)
