// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang: throwing and catching framework exceptions.
//
// Throwable is the root of the Srishti exception hierarchy (like
// java.lang.Throwable); Exception and its subclasses such as
// IllegalArgumentException specialize it. Each carries a message retrievable
// via getMessage(), and they are thrown / caught with native C++ try/catch.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::basics {

class ExceptionsDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Catch the generic root type.
      try {
         throw Throwable("something went wrong"_s);
      } catch (const Throwable& t) {
         System::out.println("caught Throwable: "_s + t.getMessage());
      }

      // A more specific subclass; catch it by its own type.
      try {
         throw IllegalArgumentException("capacity must be positive"_s);
      } catch (const IllegalArgumentException& e) {
         System::out.println("caught IllegalArgumentException: "_s + e.getMessage());
      }

      // A subclass is still a Throwable, so a base-type handler catches it too.
      try {
         throw IllegalArgumentException("bad arg"_s);
      } catch (const Throwable& t) {
         System::out.println("caught as Throwable: "_s + t.getMessage());
      }
   }
};
} // namespace com::example::lang::basics

SRISHTI_MAIN(com::example::lang::basics::ExceptionsDemo)
