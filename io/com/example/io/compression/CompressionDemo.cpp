// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / io.compression: deflate round-trip.
//
// Deflater compresses a byte array and Inflater decompresses it again, the same
// way java.util.zip.Deflater / Inflater work. finish(input) compresses a
// complete payload in one call; inflate(compressed) expects a complete
// compressed stream and returns the original bytes.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/io/compression/Deflater.hpp"
#include "com/srishticpp/io/compression/Inflater.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::io::compression;
// lang namespace: String, System, Array and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::io::compression {

class CompressionDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A repetitive payload compresses well, which makes the size drop visible.
      String        text     = "srishti srishti srishti srishti srishti srishti srishti"_s;
      Array<subyte> original = text.getBytes();

      // Compress the whole payload in a single finish(...) call.
      Deflater      deflater;
      Array<subyte> compressed = deflater.finish(original);

      System::out.println("original   bytes = "_s + original.length());
      System::out.println("compressed bytes = "_s + compressed.length());

      // Decompress and confirm we recovered the exact original text.
      Inflater      inflater;
      Array<subyte> restored = inflater.inflate(compressed);
      String        roundTrip(restored);

      System::out.println("restored         = "_s + roundTrip);
      System::out.println("matches original = "_s + roundTrip.equals(text));
   }
};
} // namespace com::example::io::compression

SRISHTI_MAIN(com::example::io::compression::CompressionDemo)
