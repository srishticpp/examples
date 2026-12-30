// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MobileResources.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The opener over the Tasks application's resources.
 */

#include "com/example/uimarkup/mobile/MobileResources.hpp"
#include "com/srishticpp/io/ByteArrayInputStream.hpp"

namespace com::example::uimarkup::mobile {
using com::srishticpp::io::ByteArrayInputStream;

Function<SafePointer<InputStream>(String)> MobileResources::opener() {
   return(Function<SafePointer<InputStream>(String)>([](String name) {
         const String found = text(name);

         if (found.isNull()) {
            return (SafePointer<InputStream>(null));
         }
         return (SafePointer<InputStream>(SafePointer<ByteArrayInputStream>::create(found.getBytes())));
      }));
}
} // namespace com::example::uimarkup::mobile
