/*
 * Monotonic IMAP command tag generator for the IMAP client examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_IMAPCLIENT_TAGGENERATOR_HPP
#define COM_EXAMPLE_IMAPCLIENT_TAGGENERATOR_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::imapclient {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Hands out IMAP command tags "D1", "D2", ... in order.
 *
 * Every IMAP command carries a tag that its completion echoes, which is how
 * a client matches a response to the command it sent. Copies share one
 * counter. Not thread-safe: an example drives one connection from one thread.
 *
 * @since SCPP1.0
 */
class TagGenerator : public DefaultObject {
public:

   /// @brief Creates a generator whose first tag is "D1".
   TagGenerator();

   ~TagGenerator() override;

   /**
    * @brief Returns the next tag.
    *
    * @return "D" followed by one more than the previous tag's number
    */
   String next();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::imapclient

#endif // COM_EXAMPLE_IMAPCLIENT_TAGGENERATOR_HPP
