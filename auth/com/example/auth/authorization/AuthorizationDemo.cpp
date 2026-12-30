// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti auth: decide what an authenticated caller is allowed to do.
//
// Authentication answers "who is this?"; authorization answers "may they do
// this?". Keeping them apart is why the same Authentication value works behind
// a password login, an API key, or an externally issued bearer token.
//
// An Authentication carries a Principal plus the roles and permissions granted
// to it. A requirement expresses what an operation needs, and the decision is a
// three-state value -- GRANTED, DENIED, or ABSTAIN. Abstain matters: a voter
// with no opinion must not be read as approval.
//
// Fully in-process: no database, no directory, no network.
#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationMethod.hpp"
#include "com/srishticpp/auth/AuthorizationDecision.hpp"
#include "com/srishticpp/auth/Permission.hpp"
#include "com/srishticpp/auth/PermissionRequirement.hpp"
#include "com/srishticpp/auth/Principal.hpp"
#include "com/srishticpp/auth/Role.hpp"
#include "com/srishticpp/collection/HashSet.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::auth;
using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::auth::authorization {

/// Decides what an authenticated caller may do from its roles and permissions.
class AuthorizationDemo {
public:
   static void main(sunused const Array<String>& args) {
      HashSet<Role>       roles;
      HashSet<Permission> permissions;

      roles.add(Role("release-engineer"_s));
      permissions.add(Permission("deployment.create"_s));

      // What a successful login produces. The method is recorded, so an
      // audit trail can tell a password login from a bearer token.
      const Authentication caller = Authentication::authenticated(
         Principal::user("42"_s, "Ada"_s), roles, permissions,
         AuthenticationMethod::password());

      System::out.println("authenticated = "_s + caller.isAuthenticated());
      System::out.println("principal     = "_s + caller.principal().name());
      System::out.println("may deploy    = "_s +
                          caller.hasPermission("deployment.create"_s));
      System::out.println("may delete    = "_s +
                          caller.hasPermission("deployment.delete"_s));

      // A requirement names what an operation needs, separately from who is
      // asking -- so the rule can be declared next to the operation.
      const PermissionRequirement needsDeploy(Permission("deployment.create"_s));
      System::out.println("requirement   = "_s + needsDeploy.permission().name());

      // Three states, not two.
      report(AuthorizationDecision::granted("deploy.policy"_s));
      report(AuthorizationDecision::denied("missing_role"_s));
      report(AuthorizationDecision::abstain());
   }

private:
   static void report(const AuthorizationDecision& decision) {
      const String state = decision.isGranted() ? "GRANTED"_s
                         : decision.isDenied()  ? "DENIED"_s
                                                : "ABSTAIN"_s;

      System::out.println("decision      = "_s + state +
                          (decision.reasonCode().isEmpty()
                           ? ""_s : " ("_s + decision.reasonCode() + ")"_s));
   }
};
} // namespace com::example::auth::authorization

SRISHTI_MAIN(com::example::auth::authorization::AuthorizationDemo)
