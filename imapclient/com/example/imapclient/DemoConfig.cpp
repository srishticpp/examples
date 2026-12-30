/*
 * Endpoint and credentials of an IMAP client example, read from the environment.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/imapclient/DemoConfig.hpp"

#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::imapclient {

struct DemoConfig::Data {
   String dHost;
   sint   dPort { 993_si };
   sbool  dPlaintext { false };
   String dUser;
   String dPassword;
   String dToken;
};

DemoConfig::DemoConfig()
   : mData(SafePointer<Data>::create()) {
}

DemoConfig::~DemoConfig() = default;

DemoConfig DemoConfig::fromEnvironment() {
   DemoConfig   config;
   const String portText = System::getEnv("SRISHTI_IMAP_DEMO_PORT"_s);
   const String security = System::getEnv("SRISHTI_IMAP_DEMO_SECURITY"_s);

   config.mData->dHost      = System::getEnv("SRISHTI_IMAP_DEMO_HOST"_s);
   config.mData->dPort      = portText.isNull() ? 993_si : Integer::parseInt(portText);
   config.mData->dPlaintext = !security.isNull() && security.equalsIgnoreCase("plaintext"_s);
   config.mData->dUser      = System::getEnv("SRISHTI_IMAP_DEMO_USER"_s);
   config.mData->dPassword  = System::getEnv("SRISHTI_IMAP_DEMO_PASS"_s);
   config.mData->dToken     = System::getEnv("SRISHTI_IMAP_DEMO_TOKEN"_s);
   return(config);
}

String DemoConfig::getHost() const {
   return(mData->dHost);
}

sint DemoConfig::getPort() const {
   return(mData->dPort);
}

sbool DemoConfig::isPlaintext() const {
   return(mData->dPlaintext);
}

String DemoConfig::getUser() const {
   return(mData->dUser);
}

String DemoConfig::getPassword() const {
   return(mData->dPassword);
}

String DemoConfig::getToken() const {
   return(mData->dToken);
}

sbool DemoConfig::hasHost() const {
   return(!mData->dHost.isNull());
}

sbool DemoConfig::hasPassword() const {
   return(!mData->dUser.isNull() && !mData->dPassword.isNull());
}

sbool DemoConfig::hasToken() const {
   return(!mData->dUser.isNull() && !mData->dToken.isNull());
}
} // namespace com::example::imapclient
