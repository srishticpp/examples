/*
 * Route handler that answers with a streamed file download.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WEB_FILEDOWNLOADHANDLER_HPP
#define COM_EXAMPLE_WEB_FILEDOWNLOADHANDLER_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/web/WebRequest.hpp"
#include "com/srishticpp/web/WebResponse.hpp"
#include "com/srishticpp/web/routing/RouteHandler.hpp"

namespace com::example::web {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::web::WebRequest;
using com::srishticpp::web::WebResponse;
using com::srishticpp::web::routing::RouteHandler;
/// @endcond

/**
 * @brief A route handler that sends one file as application/octet-stream.
 *
 * The body is a FileStreamingBody, so the file is read while the response is
 * written. Copies share one state; the file never changes after construction.
 */
class FileDownloadHandler final : public RouteHandler {
public:

   /**
    * @brief Creates a handler that serves the given file.
    *
    * @param file the file every request downloads
    */
   explicit FileDownloadHandler(const File& file);

   /**
    * @brief Answers the file as a streamed body.
    *
    * @param request the request, unused
    * @return the download response
    */
   WebResponse handle(WebRequest request) override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::web

#endif // COM_EXAMPLE_WEB_FILEDOWNLOADHANDLER_HPP
