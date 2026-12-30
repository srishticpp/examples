// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / util: seeded pseudo-random numbers.
//
// Random mirrors java.util.Random. Constructing it with an explicit seed makes
// the sequence reproducible, so this demo prints fixed values every run. We draw
// a bounded int (a die roll), an unbounded int, a long, and a boolean.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/util/Random.hpp"

using com::srishticpp::util::Random;
// lang namespace: String, System and the primitive types/literals (42_sl).
using namespace com::srishticpp::lang;

namespace com::example::util {

class RandomDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Seed for reproducibility: the same seed always yields the same sequence.
      Random rng(42_sl);

      System::out.println("die roll [0,6) = "_s + rng.nextInt(6_si));
      System::out.println("next int       = "_s + rng.nextInt());
      System::out.println("next long      = "_s
                          + String::valueOf(rng.nextLong()));
      System::out.println("next boolean   = "_s + rng.nextBoolean());
   }
};
} // namespace com::example::util

SRISHTI_MAIN(com::example::util::RandomDemo)
