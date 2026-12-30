/*
 * Runnable guide for the current lang reflection API.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Person.hpp"
#include "com/example/lang/reflection/PersonStatus.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Any.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/reflect/Annotation.hpp"
#include "com/srishticpp/lang/reflect/Constructor.hpp"
#include "com/srishticpp/lang/reflect/EnumConstant.hpp"
#include "com/srishticpp/lang/reflect/Field.hpp"
#include "com/srishticpp/lang/reflect/Method.hpp"
#include "com/srishticpp/lang/reflect/Parameter.hpp"
#include "com/srishticpp/lang/reflect/TypeDescriptor.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::lang::reflect;

namespace com::example::lang::reflection {

/**
 * Walks the whole reflection API over the Person sample: metadata, generic
 * types, constructor parameters, field and method access, reflective
 * construction, the registry and enum constants.
 */
class ReflectionGuide {
public:
   static void main(sunused const Array<String>& args) {
      Class person = Class::of<Person>();
      Class byName = Class::forName(person.getName());

      System::out.println("Class::forName works = "_s + (byName == person));
      showClassMetadata(person);
      showFieldsAndGenericTypes(person);
      showConstructorParameters(person);
      showFieldAndMethodInvocation(person);
      showConstruction(person);
      showRegistryAndEnum();
   }

private:
   static void printAnnotations(const String& label, const Array<Annotation>& annotations) {
      System::out.println(label + " annotations = "_s + annotations.length());
      for (const Annotation& annotation : annotations) {
         System::out.println("  @"_s + annotation.getName());
      }
   }

   static void showClassMetadata(const Class& cls) {
      System::out.println("class = "_s + cls.getName());
      System::out.println("simpleName = "_s + cls.getSimpleName());
      System::out.println("fields = "_s + cls.getFields().length());
      System::out.println("methods = "_s + cls.getMethods().length());
      System::out.println("constructors = "_s + cls.getConstructors().length());
      printAnnotations("class"_s, cls.getAnnotations());
   }

   static void showFieldsAndGenericTypes(const Class& cls) {
      for (const Field& field : cls.getFields()) {
         TypeDescriptor type = field.getGenericType();
         System::out.formatln("field {} : {}"_s, field.getName(), type.getName());
         if (type.hasTypeArguments()) {
            System::out.println("  first type argument = "_s +
                                type.getTypeArguments()[0_si].getRawType().getSimpleName());
         }
         printAnnotations("  field "_s + field.getName(), field.getAnnotations());
      }
   }

   static void showConstructorParameters(const Class& cls) {
      Constructor constructor =
         cls.getConstructor(Array<Class>::of(Class::of<String>(), Class::of<String>(), Class::of<sint>()));

      System::out.println("constructor = "_s + constructor.toString());
      for (const Parameter& parameter : constructor.getParameters()) {
         System::out.formatln(
            "  param {} {} : {}"_s,
            parameter.getIndex(), parameter.getName(), parameter.getType().getSimpleName());
         printAnnotations("  param "_s + parameter.getName(), parameter.getAnnotations());
      }
   }

   static void showFieldAndMethodInvocation(const Class& cls) {
      Person person("u-001"_s, "Ada Lovelace"_s, 36_si);

      Field fullName = cls.getField("fullName"_s);

      System::out.println("field read = "_s + fullName.getValue(person).get<String>());
      fullName.setValue(person, Any::of("Grace Hopper"_s));
      System::out.println("field write = "_s + person.getFullName());

      Method describe = cls.getMethod("describe"_s);
      System::out.println("method invoke = "_s + describe.invoke(person).get<String>());

      Method addYears = cls.getMethod("addYears"_s, Array<Class>::of(Class::of<sint>()));
      addYears.invoke(person, Array<Any>::of(Any::of(2_si)));
      System::out.println("after addYears = "_s + person.getAge());
   }

   static void showConstruction(const Class& cls) {
      SafePointer<Person> empty = cls.newInstance<Person>();

      empty->setId("u-empty"_s);
      empty->setFullName("Empty User"_s);
      System::out.println("default newInstance = "_s + empty->describe());

      Constructor constructor =
         cls.getConstructor(Array<Class>::of(Class::of<String>(), Class::of<String>(), Class::of<sint>()));
      SafePointer<Object> object = constructor.newInstance(
         Array<Any>::of(Any::of("u-002"_s), Any::of("Alan Turing"_s), Any::of(41_si)));
      Person& person = Class::cast<Person>(object.get());
      System::out.println("constructor newInstance = "_s + person.describe());
   }

   static void showRegistryAndEnum() {
      Class person = Class::of<Person>();

      System::out.println("person registered = "_s + Class::hasClass(person.getName()));
      System::out.println("person assignable from itself = "_s + person.isAssignableFrom(person));

      Class status = Class::of<PersonStatus>();
      for (const EnumConstant& constant : status.getEnumConstants()) {
         System::out.formatln("enum {} = {}"_s, constant.getOrdinal(), constant.getName());
      }
      System::out.println("enum name for ACTIVE = "_s +
                          status.getEnumName(Any::of(PersonStatus::ACTIVE)));
   }
};
} // namespace com::example::lang::reflection

SRISHTI_MAIN(com::example::lang::reflection::ReflectionGuide)
