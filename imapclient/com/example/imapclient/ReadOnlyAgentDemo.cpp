// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti mail: read-only access for autonomous agents.
//
// An agent that only needs to read a mailbox should be handed a client
// that cannot mutate it. The framework offers two complementary layers:
//
//   * MailAccessPolicy — a runtime gate. `MailAccessPolicy::readOnly()`
//     permits reads (list, search, read metadata and bodies) and denies
//     every mutation (flag changes, move, delete, expunge) before any
//     byte reaches the server. `unrestricted()` allows everything.
//
//   * AgentMailClient / ReadOnlyMailClient — a compile-time facade. The
//     `AgentMailClient` interface simply has no mutating methods, so an
//     agent given one cannot call a mutation at all; `ReadOnlyMailClient`
//     wraps a full `MailClient` to expose exactly that surface.
//
// This example needs no network: it queries `MailAccessPolicy::readOnly()`
// for a representative set of permissions and prints the decision, showing
// the read-versus-mutate boundary the IMAP client enforces.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mail/MailAccessPolicy.hpp"
#include "com/srishticpp/mail/MailOperationContext.hpp"
#include "com/srishticpp/mail/MailPermission.hpp"
#include "com/srishticpp/mail/MailboxId.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail;


namespace com::example::imapclient {

/// Runnable example: read-only access for autonomous agents.
class ReadOnlyAgentDemo {
public:
   static void main(sunused const Array<String>& args) {
      const MailOperationContext context =
         MailOperationContext()
         .withMailbox(MailboxId("INBOX"_s))
         .withRequester("agent-7"_s);

      report(MailAccessPolicy::readOnly(), "MailAccessPolicy::readOnly()"_s,
             context);
      System::out.println(""_s);
      report(MailAccessPolicy::unrestricted(),
             "MailAccessPolicy::unrestricted()"_s, context);

      System::out.println(""_s);
      System::out.println("An agent handed an AgentMailClient (or a"_s);
      System::out.println("ReadOnlyMailClient wrapping a MailClient) has no"_s);
      System::out.println("mutating methods to call in the first place, so"_s);
      System::out.println("read-only access is structural, not merely gated."_s);
   }

private:
   // Prints the policy's decision for a representative set of permissions.
   static void report(MailAccessPolicy& policy, const String& policyName,
                      const MailOperationContext& context) {
      System::out.println("under "_s + policyName + ":"_s);
      show(policy, context, "list mailboxes    "_s, MailPermission::LIST_MAILBOXES);
      show(policy, context, "read metadata     "_s, MailPermission::READ_MESSAGE_METADATA);
      show(policy, context, "read body         "_s, MailPermission::READ_MESSAGE_BODY);
      show(policy, context, "search            "_s, MailPermission::SEARCH_MESSAGES);
      show(policy, context, "modify flags      "_s, MailPermission::MODIFY_FLAGS);
      show(policy, context, "move messages     "_s, MailPermission::MOVE_MESSAGES);
      show(policy, context, "delete messages   "_s, MailPermission::DELETE_MESSAGES);
      show(policy, context, "expunge messages  "_s, MailPermission::EXPUNGE_MESSAGES);
   }

   // Prints one permission and whether the policy allows it.
   static void show(MailAccessPolicy& policy, const MailOperationContext& context,
                    const String& label, MailPermission permission) {
      const sbool allowed = policy.allows(permission, context);

      System::out.println("  "_s + label + (allowed ? " ALLOW"_s : " DENY"_s));
   }
};
} // namespace com::example::imapclient

SRISHTI_MAIN(com::example::imapclient::ReadOnlyAgentDemo)
