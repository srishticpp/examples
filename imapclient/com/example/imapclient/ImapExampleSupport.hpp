/*
 * Shared helpers for the IMAP client examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// The IMAP examples talk to a server over the Srishti `net` sockets and
// drive the protocol directly, so every example can show the exact
// command/response dialogue an IMAP client performs. Two concerns are
// common to all of them:
//
//   * Configuration from the environment (DemoConfig). Credentials NEVER
//     travel on the command line, so each example reads its endpoint and
//     credentials from SRISHTI_IMAP_DEMO_* variables and exits gracefully
//     when they are unset; printMissingHostHint() says what to set.
//
//   * A tagged command/response exchange. exchange() sends one tagged
//     command and prints every response line up to (and including) the
//     tagged completion, redacting the command text when it carries a
//     secret.
//
// These helpers use only the public `lang` surface, the same surface an
// application embedding the IMAP client already links.
#pragma once

#ifndef COM_EXAMPLE_IMAPCLIENT_IMAPEXAMPLESUPPORT_HPP
#define COM_EXAMPLE_IMAPCLIENT_IMAPEXAMPLESUPPORT_HPP

#include "com/srishticpp/lang/Reader.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/lang/Writer.hpp"

namespace com::example::imapclient {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Static helpers the IMAP client examples share.
 *
 * Holds no state, so it is not an Object and cannot be instantiated.
 *
 * @since SCPP1.0
 */
class ImapExampleSupport final {
public:
   ImapExampleSupport() = delete;

   /// @brief Prints the "set these variables" hint used when SRISHTI_IMAP_DEMO_HOST is unset.
   static void printMissingHostHint();

   /**
    * @brief Quotes one IMAP string argument, escaping backslash and quote.
    *
    * @param value the text to quote
    * @return the value in double quotes
    */
   static String quoted(const String& value);

   /**
    * @brief Sends one tagged command and prints the responses up to its completion.
    *
    * @param reader the connection's response lines
    * @param writer the connection's command channel
    * @param tag the tag this command carries
    * @param command the command text after the tag
    * @param redacted when not empty, printed in place of the command, which
    *        is how LOGIN and AUTHENTICATE keep their secrets out of the log;
    *        the bytes on the wire are unchanged
    * @return true when the tagged completion was OK
    */
   static sbool exchange(Reader& reader, Writer& writer, const String& tag,
                         const String& command, const String& redacted = String::EMPTY);
};
} // namespace com::example::imapclient

#endif // COM_EXAMPLE_IMAPCLIENT_IMAPEXAMPLESUPPORT_HPP
