// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti nio: a ByteBuffer is a cursor over bytes, not a byte array.
//
// The whole API turns on three positions -- position, limit, capacity -- and
// one rule: you fill a buffer, then flip() it to drain it. Forgetting flip()
// is the single most common nio mistake, so this example shows what the
// numbers look like at each step.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/nio/ByteBuffer.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::nio;

namespace com::example::io::buffers {

class ByteBufferDemo {
public:
   static void main(sunused const Array<String>& args) {
      ByteBuffer buffer = ByteBuffer::allocate(8_si);

      report("allocated"_s, buffer);

      // Filling moves position forward; limit stays at capacity.
      buffer.put(static_cast<subyte>(10));
      buffer.put(static_cast<subyte>(20));
      buffer.put(static_cast<subyte>(30));
      report("after 3 put"_s, buffer);

      // flip() sets limit to position and position to 0: "stop writing, start
      // reading, and read exactly what I wrote".
      buffer.flip();
      report("after flip"_s, buffer);

      while (buffer.hasRemaining()) {
         System::out.println("  read "_s + static_cast<sint>(buffer.get()));
      }
      report("after drain"_s, buffer);

      // clear() rewinds for the next fill. It does not erase anything -- it
      // only resets the cursors, which is why the old bytes are still there.
      buffer.clear();
      report("after clear"_s, buffer);
   }

private:
   static void report(const String& label, const ByteBuffer& buffer) {
      System::out.formatln(
         "{}: position={} limit={} capacity={} remaining={}"_s,
         label, buffer.position(), buffer.limit(), buffer.capacity(), buffer.remaining());
   }
};
} // namespace com::example::io::buffers

SRISHTI_MAIN(com::example::io::buffers::ByteBufferDemo)
