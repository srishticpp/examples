// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang.reflect: Class metadata introspection.
//
// The com::srishticpp::lang::reflect package is the Srishti analogue of
// java.lang.reflect together with java.lang.Class. It lets a program ask, at
// runtime, "what does this type look like?" -- its name, fields, methods and
// constructors -- exactly like Java's Class.forName(...) /
// getDeclaredFields() / getDeclaredMethods().
//
// Types are registered with the SR_CLASS / SR_FIELD / SR_METHOD macros: one
// SR_CLASS block per type, in its own .reflect.cpp, lists its members. The
// class registers when the program loads and its metadata is built on first
// use, so no codegen step is needed. Author.reflect.cpp holds this demo's
// registration; CMake's srishti_reflection() compiles it that way.
#include "com/example/lang/reflection/Author.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/reflect/Field.hpp"
#include "com/srishticpp/lang/reflect/Method.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::lang::reflect;


namespace com::example::lang::reflection {

class MetadataDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Class::of<T>() returns the registered Class handle for a compile-time type.
      Class cls = Class::of<Author>();

      // getSimpleName() drops namespace qualifiers; getName() is fully qualified.
      System::out.println("simpleName = "_s + cls.getSimpleName());
      System::out.println("name       = "_s + cls.getName());

      // Class::forName(name) is the runtime, string-based lookup (like Java's
      // Class.forName). It is strict: it throws if the class is not registered.
      Class byName = Class::forName(cls.getName());
      System::out.println("forName == of<Author>() ? "_s + (byName == cls));

      // getDeclaredFields() lists the fields registered via SR_FIELD.
      Array<Field> fields = cls.getDeclaredFields();
      System::out.println("fields ("_s + fields.length() + "):"_s);
      for (const Field& field : fields) {
         System::out.formatln("  - {} : {}"_s, field.getName(), field.getType().getName());
      }

      // getDeclaredMethods() lists the methods registered via SR_METHOD.
      Array<Method> methods = cls.getDeclaredMethods();
      System::out.println("methods ("_s + methods.length() + "):"_s);
      for (const Method& method : methods) {
         System::out.formatln("  - {}() -> {}"_s, method.getName(), method.getReturnType().getName());
      }
   }
};
} // namespace com::example::lang::reflection

SRISHTI_MAIN(com::example::lang::reflection::MetadataDemo)
