// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti messaging: build a typed message the way a broker adapter expects it.
//
// The messaging module is a set of CONTRACTS, not a broker. It defines the
// message, the destinations, the producer/consumer interfaces and the delivery
// semantics; a provider adapter supplies the transport. That separation is why
// the same application code survives a move between brokers.
//
// This example stays entirely in the message model, so it needs no broker: it
// builds a message, reads it back, and shows what each field is for.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/messaging/core/DeliveryMode.hpp"
#include "com/srishticpp/messaging/core/Message.hpp"
#include "com/srishticpp/messaging/core/MessageHeaders.hpp"
#include "com/srishticpp/messaging/core/Queue.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::messaging::core;
using namespace com::srishticpp::time;

namespace com::example::messaging {

/// Builds a typed message with headers the way a broker adapter receives it, with no broker running.
class MessageModelDemo {
public:
   static void main(sunused const Array<String>& args) {
      const Message<String> message =
         Message<String>::builder()
         .payload("order-created"_s)
         // Headers carry routing and tenancy metadata. They are not the
         // payload: a consumer can filter on them without deserializing.
         .header("tenantId"_s, "north"_s)
         .header("schemaVersion"_s, "2"_s)
         // correlationId is what ties a reply back to its request.
         .correlationId("request-7"_s)
         // replyTo names where the answer should go, so the sender does not
         // have to be told out of band.
         .replyTo(Queue("order-replies"_s))
         // A message that is no longer useful after five minutes should not be
         // delivered late; the broker drops it instead.
         .timeToLive(Duration::ofMinutes(5_sl))
         .priority(5_si)
         .build();

      System::out.println("payload        = "_s + message.payload());
      System::out.println("correlationId  = "_s + message.correlationId());
      System::out.println("priority       = "_s + message.priority());

      const MessageHeaders headers = message.headers();
      System::out.println("tenantId       = "_s + headers.get("tenantId"_s));
      System::out.println("schemaVersion  = "_s + headers.get("schemaVersion"_s));
   }
};
} // namespace com::example::messaging

SRISHTI_MAIN(com::example::messaging::MessageModelDemo)
