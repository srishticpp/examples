// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti mail: build an email message without choosing a transport.
//
// The mail module is the provider-neutral EMAIL MODEL -- addresses, headers,
// bodies, attachments, mailbox contracts. It sends nothing. `smtpclient` sends
// it and `imapclient` reads mailboxes; both speak these same types, so a
// message built here can be handed to either without conversion.
//
// Everything is immutable and built through a builder, so a half-populated
// message cannot escape into your application.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mail/EmailAddress.hpp"
#include "com/srishticpp/mail/EmailAddressList.hpp"
#include "com/srishticpp/mail/EmailHtmlBody.hpp"
#include "com/srishticpp/mail/EmailMessage.hpp"
#include "com/srishticpp/mail/EmailTextBody.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail;

namespace com::example::mail {

/// Runnable example: build an email message without choosing a transport.
class EmailMessageDemo {
public:
   static void main(sunused const Array<String>& args) {
      const EmailMessage message =
         EmailMessage::newBuilder()
         .from(EmailAddressList::of(EmailAddress("orders@example.com"_s)))
         // of() takes one address; the Array constructor takes several.
         .to(EmailAddressList(Array<EmailAddress>::of(
                                 EmailAddress("ada@example.com"_s),
                                 EmailAddress("grace@example.com"_s))))
         .subject("Your order shipped"_s)
         // A text body and an HTML body together form a multipart/alternative
         // message: the reader's client picks whichever it can render.
         .textBody(EmailTextBody("Your order is on its way."_s))
         .htmlBody(EmailHtmlBody("<p>Your order is <b>on its way</b>.</p>"_s))
         .build();

      System::out.println("subject     = "_s + message.subject());
      System::out.println("from count  = "_s + message.from().size());
      System::out.println("to count    = "_s + message.to().size());
      System::out.println("first to    = "_s + message.to().get(0_si).toString());
      System::out.println("has html    = "_s + !message.htmlBody().isNull());
      System::out.println("has text    = "_s + !message.textBody().isNull());
   }
};
} // namespace com::example::mail

SRISHTI_MAIN(com::example::mail::EmailMessageDemo)
