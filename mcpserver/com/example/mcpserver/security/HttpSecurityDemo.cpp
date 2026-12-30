// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: the Streamable HTTP authorization policy.
//
// Authentication itself belongs to the HttpServer access control (Basic auth
// over users.json/roles.json) or a front proxy — including TLS. On top of
// that, StreamableHttpMcpOptions declares the MCP-level policy: require an
// authenticated principal (401 otherwise), require one of a set of roles
// (403 otherwise), and validate a present Origin header against an exact
// allowlist (the defence against DNS rebinding; the empty allowlist rejects
// every cross-origin request by default). This sample evaluates the policy
// seam directly for a range of callers — deterministic and offline.
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/server/McpPrincipal.hpp"
#include "com/srishticpp/mcp/server/transport/http/StreamableHttpMcpHandler.hpp"

using com::srishticpp::collection::ArrayList;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp::server::transport::http;

namespace com::example::mcpserver::security {

/// Runnable example: the Streamable HTTP authorization policy.
class HttpSecurityDemo {
public:
   static void main(sunused const Array<String>& args) {
      // The policy a hardened deployment would mount: authenticated callers
      // holding the "mcp" or "admin" role, browsers only from the app origin.
      StreamableHttpMcpOptions policy;

      policy.setRequireAuthentication(true)
      .addRequiredRole("mcp"_s)
      .addRequiredRole("admin"_s)
      .addAllowedOrigin("https://app.example.com"_s);

      ArrayList<String> operatorRoles;
      operatorRoles.add("mcp"_s);

      ArrayList<String> auditorRoles;
      auditorRoles.add("auditor"_s);

      McpPrincipal operatorUser("olivia"_s, operatorRoles);
      McpPrincipal auditorUser("alice"_s, auditorRoles);
      McpPrincipal anonymous(null);

      // 0 = allowed; otherwise the HTTP status the handler answers with.
      check(policy, "operator, no Origin           "_s, String::SNULL,
            operatorUser);
      check(policy, "operator, app origin          "_s,
            "https://app.example.com"_s, operatorUser);
      check(policy, "operator, foreign origin      "_s,
            "https://evil.example"_s, operatorUser);
      check(policy, "auditor (no mcp/admin role)   "_s, String::SNULL,
            auditorUser);
      check(policy, "anonymous                     "_s, String::SNULL, anonymous);

      // Sessions add one more rule at runtime: each session is bound to the
      // principal that created it — presenting another identity's
      // Mcp-Session-Id is rejected with 403.
      System::out.println(""_s);
      System::out.println("plus: sessions are bound to their creating"_s);
      System::out.println("principal; a stolen session id answers 403."_s);
   }

private:
   static void check(const StreamableHttpMcpOptions& policy,
                     const String& label, const String& origin,
                     const McpPrincipal& principal) {
      sint status = StreamableHttpMcpHandler::authorizationStatus(
         policy, origin, principal);

      System::out.formatln("{} -> {}"_s, label, (status == 0_si ? "allowed"_s
                          : String::valueOf(status)));
   }
};
} // namespace com::example::mcpserver::security

SRISHTI_MAIN(com::example::mcpserver::security::HttpSecurityDemo)
