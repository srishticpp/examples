/*
 * Sample type ConstructorDemo builds reflectively.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Contact.hpp"

namespace com::example::lang::reflection {

Contact::Contact() = default;

Contact::Contact(String name, sint age)
   : name(name),
   age(age) {
}
} // namespace com::example::lang::reflection
