/*
 * Sample type whose metadata MetadataDemo lists.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Author.hpp"

namespace com::example::lang::reflection {

String Author::greeting() const {
   return("Hi, I am "_s + name);
}
} // namespace com::example::lang::reflection
