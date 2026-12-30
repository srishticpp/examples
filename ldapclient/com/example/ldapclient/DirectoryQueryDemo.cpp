// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti LDAP: build a directory query safely, without contacting a server.
//
// The interesting part of LDAP from an application's point of view is the
// QUERY, and the dangerous part is building it from user input. LdapFilter's
// factory methods escape their arguments, so a value containing "*" or "(" is
// matched literally instead of changing the shape of the filter -- the LDAP
// equivalent of SQL injection.
//
// Constructing a request opens no connection, so this example is offline.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ldap/DistinguishedName.hpp"
#include "com/srishticpp/ldap/LdapClient.hpp"
#include "com/srishticpp/ldap/LdapFilter.hpp"
#include "com/srishticpp/ldap/LdapSearchRequest.hpp"
#include "com/srishticpp/ldap/LdapSearchScope.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ldap;

namespace com::example::ldapclient {

/// Runnable example: build a directory query safely, without contacting a server.
class DirectoryQueryDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Describing a server is not connecting to one.
      const LdapClient client = LdapClient::newBuilder()
                                .host("directory.example"_s)
                                .build();

      System::out.println("host = "_s + client.getHost());
      System::out.println("port = "_s + client.getPort() + " (389 = LDAP default)"_s);

      // A DN names where in the tree to look.
      const DistinguishedName base =
         DistinguishedName::parse("ou=people,dc=example,dc=com"_s);
      System::out.println("base = "_s + base.toString());

      // Safe: the value is escaped, so a wildcard from a user stays literal.
      const LdapFilter safe = LdapFilter::equality("uid"_s, "a*b"_s);
      System::out.println("escaped filter = "_s + safe.toString() +
                          "   (the * became \\2a)"_s);

      const LdapSearchRequest request(
         base,
         LdapSearchScope::WHOLE_SUBTREE,
         LdapFilter::equality("uid"_s, "jsmith"_s),
         // Ask for the attributes you need. Requesting none means "all", which
         // is usually more data than an application wants.
         Array<String>::of("cn"_s, "mail"_s));

      System::out.println("scope      = subtree"_s);
      System::out.println("filter     = "_s + request.getFilter().toString());
      System::out.println("attributes = "_s + request.getAttributes().length());
   }
};
} // namespace com::example::ldapclient

SRISHTI_MAIN(com::example::ldapclient::DirectoryQueryDemo)
