// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang.reflect: reading and writing fields reflectively.
//
// Field is the Srishti analogue of java.lang.reflect.Field. Once you obtain a
// Field from a Class, you can read and write that field on any instance --
// just like Java's Field.get(obj) / Field.set(obj, value).
//
// Two styles are shown:
//   * the typed, compile-time-checked field.get<Owner, Type>(obj) form, and
//   * the dynamic field.getValue(obj) / setValue(obj, Any) form that carries
//     values inside the type-erased Any container.
#include "com/example/lang/reflection/Student.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Any.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/reflect/Field.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::lang::reflect;

namespace com::example::lang::reflection {

class FieldAccessDemo {
public:
   static void main(sunused const Array<String>& args) {
      Student person;

      person.name = "Ada"_s;
      person.age  = 30_si;

      Class cls = Class::of<Student>();

      // Obtain Field handles by name.
      Field nameField = cls.getField("name"_s);
      Field ageField  = cls.getField("age"_s);

      // Read through Any and unpack the expected value type.
      System::out.println("name = "_s + nameField.getValue(person).get<String>());
      System::out.println("age  = "_s + ageField.getValue(person).get<sint>());

      nameField.setValue(person, Any::of("Grace"_s));
      System::out.println("name after set = "_s + person.name);

      // Dynamic read/write using Any (type-erased value). getValue returns an Any
      // you can query with is<T>() and get<T>(); setValue takes an Any::of(...).
      Any ageValue = ageField.getValue(person);
      System::out.println("age is sint? "_s + ageValue.is<sint>());
      System::out.println("age (Any get)    = "_s + ageValue.get<sint>());

      ageField.setValue(person, Any::of(42_si));
      System::out.println("age after Any set = "_s + person.age);
   }
};
} // namespace com::example::lang::reflection

SRISHTI_MAIN(com::example::lang::reflection::FieldAccessDemo)
