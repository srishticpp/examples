// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang.reflect: constructing objects reflectively.
//
// Constructor is the Srishti analogue of java.lang.reflect.Constructor. It
// lets you build new instances at runtime from a Class -- like Java's
// Constructor.newInstance(args...) and Class.getDeclaredConstructor(...).
//
// Two paths are shown:
//   * cls.newInstance() -- the no-arg default constructor (like Java's
//     Class.newInstance), available when SR_CONSTRUCTOR() registers a default ctor; and
//   * a parameterised Constructor obtained via getConstructor(parameterTypes)
//     and invoked with newInstanceAs<T>(args...).
#include "com/example/lang/reflection/Contact.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/reflect/Constructor.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::lang::reflect;

namespace com::example::lang::reflection {

class ConstructorDemo {
public:
   static void main(sunused const Array<String>& args) {
      Class cls = Class::of<Contact>();

      System::out.println("hasDefaultConstructor? "_s + cls.hasDefaultConstructor());

      // Default construction: newInstance() returns a SafePointer<Object>.
      SafePointer<Contact> blank = cls.newInstance<Contact>();
      System::out.println("default name is empty? "_s + blank->name.isEmpty());

      // Parameterised construction: look the constructor up by its parameter
      // types, then invoke it.
      Array<Class> params = Array<Class>::of(Class::of<String>(), Class::of<sint>());
      System::out.println("hasConstructor(String, sint)? "_s + cls.hasConstructor(params));

      Constructor ctor = cls.getConstructor(params);
      System::out.println("parameterCount = "_s + ctor.getParameterCount());

      SafePointer<Contact> person = Class::cast<Contact>(
         ctor.newInstance(Array<Any>::of(Any::of("Linus"_s), Any::of(33_si))));
      System::out.println("constructed name = "_s + person->name);
      System::out.println("constructed age  = "_s + person->age);
   }
};
} // namespace com::example::lang::reflection

SRISHTI_MAIN(com::example::lang::reflection::ConstructorDemo)
