// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang.reflect: declaring and reading annotations.
//
// Annotation is the Srishti analogue of java.lang.annotation -- runtime
// metadata attached to classes, fields and methods that frameworks (ORMs,
// serializers, DI containers) read reflectively, like Java's
// AnnotatedElement.getAnnotation(...).
//
// Annotations are declared with the SR_*Annotation macros as name + key/value
// attribute pairs, and read back with hasAnnotation/getAnnotation and
// Annotation::getAttribute.
#include "com/example/lang/reflection/PersonRecord.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/reflect/Annotation.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Field.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::lang::reflect;

namespace com::example::lang::reflection {

class AnnotationsDemo {
public:
   static void main(sunused const Array<String>& args) {
      Class cls = Class::of<PersonRecord>();

      // Class-level annotation: presence check, then read its attributes.
      System::out.println("class hasAnnotation(entity)? "_s + cls.hasAnnotation("entity"_s));

      Annotation entity = cls.getAnnotation("entity"_s);
      System::out.println("entity.name   = "_s + entity.getName());
      System::out.println("entity.table  = "_s + entity.getAttribute("table"_s));
      System::out.println("entity.schema = "_s + entity.getAttribute("schema"_s));
      // getAttributeOrDefault avoids throwing on a missing key.
      System::out.println("entity.missing (default) = "_s +
                          entity.getAttributeOrDefault("missing"_s, "<none>"_s));

      // Field-level annotation.
      Field nameField = cls.getField("name"_s);
      System::out.println("field hasAnnotation(json)? "_s + nameField.hasAnnotation("json"_s));

      Annotation json = nameField.getAnnotation("json"_s);
      System::out.println("json.name  = "_s + json.getAttribute("name"_s));
   }
};
} // namespace com::example::lang::reflection

SRISHTI_MAIN(com::example::lang::reflection::AnnotationsDemo)
