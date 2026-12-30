/*
 * Streaming response body the async and streaming example sends.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/FileStreamingBody.hpp"

#include "com/srishticpp/io/FileInputStream.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Integer.hpp"

using com::srishticpp::io::FileInputStream;

namespace com::example::web {

struct FileStreamingBody::Data {
   File dFile;
};

FileStreamingBody::FileStreamingBody(const File& file) : mData(SafePointer<Data>::create()) {
   mData->dFile = file;
}

sint FileStreamingBody::contentLength() const {
   const slong length = mData->dFile.length();

   return(length <= Integer::MAX_VALUE ? static_cast<sint>(length) : -1_si);
}

void FileStreamingBody::writeTo(OutputStream& output) const {
   FileInputStream input(mData->dFile);
   // Room for one chunk, refilled from the front each time.
   const sint           capacity = 8192_si;
   DynamicArray<subyte> buffer(capacity);
   sint count = 0_si;

   while ((count = input.read(buffer, 0_si, capacity)) >= 0_si) {
      if (count > 0_si) {
         output.write(buffer, 0_si, count);
      }
   }
   input.close();
}
} // namespace com::example::web
