/*
 * What the PDF Playground's window keeps beyond its controls: the file, and which open is current.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_SESSION_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_SESSION_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
/// @endcond

/**
 * @brief What the playground's window keeps beyond its controls.
 *
 * @details The file the document came from, which Save writes back to -- null for the sample, which came from
 * no file -- and a count of the opens asked for. A reader thread that finishes for an older count than the
 * current one was overtaken by a later open, and its document is dropped rather than put over the newer. Copies
 * share one session; it is read and changed on the UI thread only.
 *
 * @par Usage
 * @code
 *   SafePointer<Session> session = SafePointer<Session>::create();
 *   const sint generation = session->beginOpen();
 *   // ... later, on the UI thread:
 *   if (session->openGeneration() == generation) { session->setFile(file); }
 * @endcode
 *
 * @since SCPP1.0
 */
class Session final : public DefaultObject {
public:

   /// A session with no file and no open asked for yet.
   Session();

   ~Session() override;

   /// The file Save writes back to, or a null `File` when there is none.
   File file() const;

   /// Sets the file Save writes back to; a null `File` makes Save ask where.
   void setFile(const File& file);

   /// The count of the opens asked for so far.
   sint openGeneration() const;

   /// Counts one more open, overtaking any still being read, and answers its count.
   sint beginOpen();

private:
   /// The file and the count of opens.
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::pdfplayground

#endif // COM_EXAMPLE_PDFPLAYGROUND_SESSION_HPP
