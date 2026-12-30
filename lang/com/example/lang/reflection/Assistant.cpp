/*
 * Sample type whose methods MethodInvokeDemo invokes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Assistant.hpp"

#include "com/srishticpp/lang/StringBuilder.hpp"

namespace com::example::lang::reflection {

String Assistant::greeting() const {
   return("Hi, I am "_s + name);
}

sint Assistant::add(sint a, sint b) const {
   return(a + b);
}

String Assistant::greet(const String& visitor) const {
   return("Hello, "_s + visitor + ", from "_s + name);
}

String Assistant::greet(const String& visitor, sint times) const {
   StringBuilder text("Hello,"_s);

   for (sint i = 0_si; i < times; ++i) {
      text.append(" "_s).append(visitor);
   }
   return(text.toString());
}
} // namespace com::example::lang::reflection
