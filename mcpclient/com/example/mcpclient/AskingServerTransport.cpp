/*
 * Scripted client transport that plays a server asking the client questions.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpclient/AskingServerTransport.hpp"

#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpMessageCodec.hpp"

using namespace com::srishticpp::json;

namespace com::example::mcpclient {

struct AskingServerTransport::Data {
   SafePointer<McpClientTransportListener> dListener { SafePointer<McpClientTransportListener>(null) };
   sbool                                   dOpen { false };
};

AskingServerTransport::AskingServerTransport()
   : mData(SafePointer<Data>::create()) {
}

AskingServerTransport::~AskingServerTransport() = default;

void AskingServerTransport::connect(const SafePointer<McpClientTransportListener>& listener) {
   mData->dListener = listener;
   mData->dOpen     = true;
}

void AskingServerTransport::send(const McpMessage& message) {
   if (message.isResponse()) {
      // The client answering one of OUR requests.
      System::out.println("client answered: "_s +
                          McpMessageCodec::encode(message));
      return;
   }
   if (message.isRequest() &&
       (message.asRequest().getMethod() ==
        McpConstants::initializeMethod())) {
      const McpInitializeResult initialized(McpProtocolVersion::currentLegacy(), McpServerCapabilities(),
                                            McpImplementation("asking-mcp"_s, "1.0.0"_s));

      deliver(McpResponse::success(
                 message.asRequest().getId(),
                 JsonElement(McpInitializeCodec::encodeResult(initialized))));
   }
}

void AskingServerTransport::ask(const McpRequest& request) {
   System::out.println("server asks:     "_s +
                       McpMessageCodec::encode(request));
   mData->dListener.get().onMessage(SafePointer<McpRequest>::create(request));
}

void AskingServerTransport::close() {
   mData->dOpen = false;
}

sbool AskingServerTransport::isOpen() const {
   return(mData->dOpen);
}

void AskingServerTransport::deliver(const McpResponse& response) {
   mData->dListener.get().onMessage(SafePointer<McpResponse>::create(response));
}
} // namespace com::example::mcpclient
