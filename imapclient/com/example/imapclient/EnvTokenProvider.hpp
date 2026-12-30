/*
 * An IMAP access-token provider that hands out a fixed token.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_IMAPCLIENT_ENVTOKENPROVIDER_HPP
#define COM_EXAMPLE_IMAPCLIENT_ENVTOKENPROVIDER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/mail/imap/ImapAccessToken.hpp"
#include "com/srishticpp/mail/imap/ImapAccessTokenProvider.hpp"

namespace com::example::imapclient {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::mail::imap::ImapAccessToken;
using com::srishticpp::mail::imap::ImapAccessTokenProvider;
/// @endcond

/**
 * @brief Token provider that returns the bearer token it was built with.
 *
 * The IMAP client asks its provider for a token at the start of every
 * authentication attempt, so a real provider refreshes an expired token from
 * an OAuth authorization server there. This one returns a token the example
 * read from the environment. Equality is identity, and toString() never
 * reveals the token.
 *
 * @since SCPP1.0
 */
class EnvTokenProvider final : public ImapAccessTokenProvider, public virtual DefaultObject {
public:

   /**
    * @brief Creates a provider for one bearer token.
    *
    * @param token the OAuth access token to hand out
    */
   explicit EnvTokenProvider(const String& token);

   ~EnvTokenProvider() override;

   /// @brief Returns the configured token as a redacting ImapAccessToken.
   ImapAccessToken accessToken() override;

   /// @brief Returns "EnvTokenProvider"; never the token.
   String toString() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::imapclient

#endif // COM_EXAMPLE_IMAPCLIENT_ENVTOKENPROVIDER_HPP
