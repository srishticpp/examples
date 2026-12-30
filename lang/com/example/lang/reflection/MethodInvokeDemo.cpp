// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang.reflect: invoking methods reflectively.
//
// Method is the Srishti analogue of java.lang.reflect.Method. After obtaining
// a Method from a Class you can call it on an instance at runtime -- just like
// Java's Method.invoke(obj, args...).
//
// Instance methods are called with method.invoke<ReturnType>(instance, args...);
// the type-erased Any-returning method.invoke(instance, ...) form is also shown.
#include "com/example/lang/reflection/Assistant.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Any.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/reflect/Method.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::lang::reflect;

namespace com::example::lang::reflection {

class MethodInvokeDemo {
public:
   static void main(sunused const Array<String>& args) {
      Assistant person;

      person.name = "Alan"_s;

      Class cls = Class::of<Assistant>();

      // No-argument instance method, typed result.
      Method greeting = cls.getMethod("greeting"_s);
      System::out.println("greeting() = "_s + greeting.invoke(person).get<String>());

      // Multi-argument instance method, typed result. Argument types must match
      // the registered signature exactly (no implicit conversion).
      Method add = cls.getMethod("add"_s);
      System::out.println("parameterCount = "_s + add.getParameterCount());
      const Any sum = add.invoke(person, Array<Any>::of(Any::of(7_si), Any::of(5_si)));
      System::out.println("add(7, 5) = "_s + sum.get<sint>());

      // Type-erased invocation: invoke(...) returns an Any you can inspect.
      Any result = greeting.invoke(person);
      System::out.println("greeting via Any is String? "_s + result.is<String>());
      System::out.println("greeting via Any = "_s + result.get<String>());

      // An overloaded method is chosen by its parameter types, as Java's
      // getMethod(name, String.class, int.class) chooses: the plain types, with
      // no const and no &.
      Method greetOnce  = cls.getMethod("greet"_s, Array<Class>::of(Class::of<String>()));
      Method greetTwice = cls.getMethod("greet"_s, Array<Class>::of(Class::of<String>(), Class::of<sint>()));
      System::out.println(greetOnce.invoke(person, Array<Any>::of(Any::of("Ada"_s))).get<String>());
      System::out.println(greetTwice.invoke(person, Array<Any>::of(Any::of("Ada"_s), Any::of(2_si))).get<String>());

      // The name alone does not say which overload, so it is refused.
      try {
         (void)cls.getMethod("greet"_s);
      } catch (const IllegalArgumentException& e) {
         System::out.println("getMethod(\"greet\") refused: "_s + e.getMessage());
      }
   }
};
} // namespace com::example::lang::reflection

SRISHTI_MAIN(com::example::lang::reflection::MethodInvokeDemo)
