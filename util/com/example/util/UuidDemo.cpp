// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / util: universally unique identifiers.
//
// UUID mirrors java.util.UUID. randomUUID() produces a random version-4 id;
// fromString(...) parses canonical text. The random value differs every run, so
// the demo prints structural facts (length, version, variant) that stay stable,
// plus a parsed fixed UUID whose output is fully deterministic.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/util/UUID.hpp"

using com::srishticpp::util::UUID;
// lang namespace: String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::util {

class UuidDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A freshly generated random (version 4) identifier.
      UUID id = UUID::randomUUID();

      System::out.println("random uuid    = "_s + id.toString());
      System::out.println("text length    = "_s + id.toString().length());
      System::out.println("version        = "_s + id.version());
      System::out.println("variant        = "_s + id.variant());

      // Parsing a fixed string round-trips to identical, deterministic text.
      UUID parsed = UUID::fromString("123e4567-e89b-12d3-a456-426614174000"_s);
      System::out.println("parsed uuid    = "_s + parsed.toString());
      System::out.println("parsed version = "_s + parsed.version());
   }
};
} // namespace com::example::util

SRISHTI_MAIN(com::example::util::UuidDemo)
