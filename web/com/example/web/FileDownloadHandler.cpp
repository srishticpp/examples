/*
 * Route handler that answers with a streamed file download.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/FileDownloadHandler.hpp"

#include "com/example/web/FileStreamingBody.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/web/StreamingBody.hpp"
#include "com/srishticpp/web/WebResponseBuilder.hpp"

using com::srishticpp::web::StreamingBody;

namespace com::example::web {

struct FileDownloadHandler::Data {
   File dFile;
};

FileDownloadHandler::FileDownloadHandler(const File& file) : mData(SafePointer<Data>::create()) {
   mData->dFile = file;
}

WebResponse FileDownloadHandler::handle(sunused WebRequest request) {
   return(WebResponse::builder()
          .header("Content-Type"_s, "application/octet-stream"_s)
          .streamingBody(SafePointer<StreamingBody>(SafePointer<FileStreamingBody>::create(mData->dFile)))
          .build());
}
} // namespace com::example::web
