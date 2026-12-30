/*
 * Endpoint and credentials of an IMAP client example, read from the environment.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_IMAPCLIENT_DEMOCONFIG_HPP
#define COM_EXAMPLE_IMAPCLIENT_DEMOCONFIG_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::imapclient {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief The endpoint and credentials an IMAP client example connects with.
 *
 * Read from the SRISHTI_IMAP_DEMO_* environment by fromEnvironment(), never
 * from argv: a password on the command line is visible to every process on
 * the machine. A variable that is unset reads as a null-state String. Copies
 * share one configuration; the examples only read it.
 *
 * @since SCPP1.0
 */
class DemoConfig : public DefaultObject {
public:

   /// @brief Creates a configuration with no host, port 993 and implicit TLS.
   DemoConfig();

   ~DemoConfig() override;

   /**
    * @brief Reads SRISHTI_IMAP_DEMO_HOST, _PORT, _SECURITY, _USER, _PASS and _TOKEN.
    *
    * @return the configuration the environment describes
    */
   static DemoConfig fromEnvironment();

   /// @brief Returns the server host (SRISHTI_IMAP_DEMO_HOST), null when unset.
   String getHost() const;

   /// @brief Returns the server port (SRISHTI_IMAP_DEMO_PORT, default 993).
   sint getPort() const;

   /// @brief Returns true when SRISHTI_IMAP_DEMO_SECURITY=plaintext asks for no TLS.
   sbool isPlaintext() const;

   /// @brief Returns the login name (SRISHTI_IMAP_DEMO_USER), null when unset.
   String getUser() const;

   /// @brief Returns the password (SRISHTI_IMAP_DEMO_PASS), null when unset.
   String getPassword() const;

   /// @brief Returns the OAuth bearer token (SRISHTI_IMAP_DEMO_TOKEN), null when unset.
   String getToken() const;

   /// @brief Returns true when a host is configured.
   sbool hasHost() const;

   /// @brief Returns true when both a user and a password are configured.
   sbool hasPassword() const;

   /// @brief Returns true when both a user and a bearer token are configured.
   sbool hasToken() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::imapclient

#endif // COM_EXAMPLE_IMAPCLIENT_DEMOCONFIG_HPP
