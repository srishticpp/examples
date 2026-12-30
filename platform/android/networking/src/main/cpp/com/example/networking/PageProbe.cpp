// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/networking/PageProbe.hpp"

#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::http::client;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;
using namespace com::srishticpp::time;

namespace com::example::networking {

namespace {

String titleOf(const String& html) {
  // Tags are case-insensitive. toLowerCase() maps ASCII only, byte for byte,
  // so an index into the lowered copy is the same index into the original.
  const String lowered = html.toLowerCase();
  const sint open = lowered.indexOf("<title>"_s);
  if (open < 0_si) {
    return "(no title)"_s;
  }
  const sint start = open + "<title>"_s.length();
  const sint close = lowered.indexOf("</title>"_s, start);
  return close < 0_si ? "(no title)"_s : html.substring(start, close).trim();
}

} // namespace

Array<String> PageProbe::fetch(const String& url) {
  // HTTPS trust on Android: Srishti's TLS reads the device's system CA store
  // (/apex/com.android.conscrypt/cacerts, then /system/etc/security/cacerts),
  // so public sites verify with no bundled certificates. Two Java-side
  // settings do NOT reach native sockets: a network_security_config.xml
  // (cleartext rules, pinning, extra CAs) and user-installed CAs. Pin or add
  // private roots in code instead, with SSLParameters::setTrustedCertificates
  // on HttpClient::Builder::sslParameters.
  HttpClient client = HttpClient::newBuilder()
                        .connectTimeout(Duration::ofSeconds(10_sl))
                        .followRedirects(true)
                        .build();
  const HttpRequest request = HttpRequest::newBuilder(URI(url))
                                .timeout(Duration::ofSeconds(20_sl))
                                .header("User-Agent"_s, "srishti-android-example"_s)
                                .GET()
                                .build();
  const HttpResponse response = client.send(request);
  const String body = response.bodyAsString();
  client.close();

  DynamicArray<String> rows;
  rows.add("section\tResponse\t"_s);
  const sint status = response.statusCode();
  rows.add(String::format("{}\tStatus\t{}"_s, status < 400_si ? "ok"_s : "fail"_s, status));
  rows.add(String::format("row\tProtocol\t{}"_s, response.version()));
  rows.add(String::format("row\tBody\t{} bytes"_s, body.length()));
  rows.add(String::format("row\tTitle\t{}"_s, titleOf(body)));
  rows.add("section\tRequest\t"_s);
  rows.add(String::format("row\tURL\t{}"_s, url));
  rows.add("note\t\tSrishti's client blocks its calling thread, so the Activity "
           "runs it on a worker and updates the screen on the main thread."_s);
  return rows.toArray();
}

} // namespace com::example::networking
