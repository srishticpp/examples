// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang: the Optional container.
//
// Optional<T> mirrors java.util.Optional: a box that may or may not hold a
// value. It lets you represent "maybe a result" without nulls, querying with
// isPresent() and extracting with get() or a fallback via orElse().
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::basics {

class OptionalDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A present Optional holds a value.
      Optional<sint> present = Optional<sint>::of(42_si);

      System::out.println("present.isPresent() = "_s + present.isPresent());
      System::out.println("present.get()       = "_s + present.get());
      System::out.println("present.orElse(99)  = "_s + present.orElse(99_si));

      // An empty Optional holds nothing; orElse supplies a fallback.
      Optional<sint> empty = Optional<sint>::empty();
      System::out.println("empty.isPresent()   = "_s + empty.isPresent());
      System::out.println("empty.orElse(99)    = "_s + empty.orElse(99_si));
   }
};
} // namespace com::example::lang::basics

SRISHTI_MAIN(com::example::lang::basics::OptionalDemo)
