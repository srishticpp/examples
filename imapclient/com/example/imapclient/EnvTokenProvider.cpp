/*
 * An IMAP access-token provider that hands out a fixed token.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/imapclient/EnvTokenProvider.hpp"

namespace com::example::imapclient {

struct EnvTokenProvider::Data {
   String dToken;
};

EnvTokenProvider::EnvTokenProvider(const String& token)
   : mData(SafePointer<Data>::create()) {
   mData->dToken = token;
}

EnvTokenProvider::~EnvTokenProvider() = default;

ImapAccessToken EnvTokenProvider::accessToken() {
   return(ImapAccessToken(mData->dToken));
}

String EnvTokenProvider::toString() const {
   return("EnvTokenProvider"_s);
}
} // namespace com::example::imapclient
