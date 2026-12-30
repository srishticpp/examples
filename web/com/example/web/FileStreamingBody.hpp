/*
 * Streaming response body the async and streaming example sends.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_FILESTREAMINGBODY_HPP
#define COM_EXAMPLE_WEB_FILESTREAMINGBODY_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/OutputStream.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/web/StreamingBody.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::web::StreamingBody;
/// @endcond

/**
 * @brief A response body that copies a file to the client in 8 KiB chunks.
 *
 * The file is read when the server writes the body, not when the body is made,
 * so a large file never sits in memory whole. Copies share one state; the file
 * never changes after construction.
 */
class FileStreamingBody final : public StreamingBody {
public:

   /**
    * @brief Creates a body that streams the given file.
    *
    * @param file the file to send
    */
   explicit FileStreamingBody(const File& file);

   /**
    * @brief Returns the file's length, or -1 when it does not fit in an sint.
    *
    * @return the exact body length in bytes, or -1 for an unknown length
    */
   sint contentLength() const override;

   /**
    * @brief Copies the file to the server's output stream.
    *
    * @param output the server-owned stream, valid only during this call
    */
   void writeTo(OutputStream& output) const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_FILESTREAMINGBODY_HPP
