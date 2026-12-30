// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti nio: read and write a file through a channel.
//
// A FileChannel is a two-way cursor over a file, and it has its own position
// independent of any buffer's. Positioned transfers -- read(buffer, position)
// -- do NOT move the channel position, which is what makes a channel usable
// from several places without them fighting over a shared cursor.
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/nio/ByteBuffer.hpp"
#include "com/srishticpp/nio/channels/FileChannel.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::nio;
using namespace com::srishticpp::nio::channels;

namespace com::example::nio {

class FileChannelDemo {
public:
   static void main(sunused const Array<String>& args) {
      File file = File::createTempFile("srishti-nio"_s, ".bin"_s);

      // --- write ----------------------------------------------------------
      FileChannel writer = FileChannel::open(file, FileChannel::Mode::WRITE);
      ByteBuffer  out    = ByteBuffer::allocate(4_si);

      out.put(static_cast<subyte>(1));
      out.put(static_cast<subyte>(2));
      out.put(static_cast<subyte>(3));
      out.put(static_cast<subyte>(4));
      out.flip();                                  // fill, then flip to drain
      System::out.println("wrote "_s + writer.write(out) + " bytes"_s);
      System::out.println("size  = "_s + writer.size());
      writer.close();

      // --- read back ------------------------------------------------------
      FileChannel reader = FileChannel::open(file, FileChannel::Mode::READ);
      ByteBuffer  in     = ByteBuffer::allocate(4_si);
      System::out.println("read  "_s + reader.read(in) + " bytes"_s);
      in.flip();
      String bytes;
      while (in.hasRemaining()) {
         bytes = bytes + static_cast<sint>(in.get()) + " "_s;
      }
      System::out.println("bytes = "_s + bytes);
      reader.close();

      file.deleteFile();
   }
};
} // namespace com::example::nio

SRISHTI_MAIN(com::example::nio::FileChannelDemo)
