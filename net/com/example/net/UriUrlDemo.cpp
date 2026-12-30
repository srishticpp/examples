// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / net: parsing URLs and URIs (no sockets).
//
// The `net` package mirrors java.net. URL and URI break an address string into
// its components (scheme/protocol, host, port, path, query, fragment) without
// opening any connection. Java analogy: java.net.URL and java.net.URI.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/net/URL.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;

namespace com::example::net {

/// Runnable example: parsing URLs and URIs (no sockets).
class UriUrlDemo {
public:
   static void main(sunused const Array<String>& args) {
      // URL parses an absolute address and exposes Java-shaped accessors.
      const URL url("https://example.com:8443/a/b?x=1#top"_s);

      System::out.println("URL protocol = "_s + url.getProtocol());
      System::out.println("URL host     = "_s + url.getHost());
      System::out.println("URL port     = "_s + url.getPort());
      System::out.println("URL default  = "_s + url.getDefaultPort());
      System::out.println("URL path     = "_s + url.getPath());
      System::out.println("URL query    = "_s + url.getQuery());
      System::out.println("URL ref      = "_s + url.getRef());

      // URI is the more general RFC 3986 parser: it understands user-info and
      // performs percent-decoding of the components it returns.
      const URI uri("https://user@example.com:8443/a%20b?q=x%2By#frag"_s);
      System::out.println("URI scheme   = "_s + uri.getScheme());
      System::out.println("URI userInfo = "_s + uri.getUserInfo());
      System::out.println("URI host     = "_s + uri.getHost());
      System::out.println("URI port     = "_s + uri.getPort());
      System::out.println("URI path     = "_s + uri.getPath());
      System::out.println("URI query    = "_s + uri.getQuery());
      System::out.println("URI fragment = "_s + uri.getFragment());
   }
};
} // namespace com::example::net

SRISHTI_MAIN(com::example::net::UriUrlDemo)
