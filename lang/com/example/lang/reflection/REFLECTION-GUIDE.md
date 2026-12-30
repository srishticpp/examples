# Lang Reflect Guide

This example folder is the compact reference for the current
`com::srishticpp::lang::reflect` API. Its classes live in the
`com::example::lang::reflection` package, which is the folder
`com/example/lang/reflection/` under the module directory.

Use it as the pattern for new reflection-enabled classes:

- Keep the ordinary C++ declarations in `Person.hpp`.
- Implement the private `struct Data` holder in `Person.cpp`, not in the
  reflection metadata header.
- Put the `SR_CLASS`, `SR_PROPERTY`, `SR_METHOD`, `SR_CONSTRUCTOR` and
  annotation metadata in `Person.reflect.cpp`, and an enum's `SR_ENUM` in its
  own `PersonStatus.reflect.cpp`: one registration source per type.
- List each `.reflect.cpp` among the program's sources and call
  `srishti_reflection(<target>)` in CMake: the classes register when the
  program loads. Nothing includes a `.reflect.cpp`, so a program includes only
  the class header.
- Query metadata through `Class` plus runtime descriptors from
  `com::srishticpp::lang::reflect`.
- Use `Array` for public metadata snapshots. Do not expose `DynamicArray` from
  reflection-facing public APIs.
- Use `SA_Param(index, name)` for generic constructor parameter names. Mapper
  annotations such as JSON/XML parameter names can override this in their own
  modules.
- Register each overload of an overloaded method with its parameter types as
  declared, `SR_METHOD(greet, (const String&))`, and the C++ qualifiers after
  the group when the overload has them, `SR_METHOD(label, () const)`. Choose
  one at run time with `getMethod(name, parameterTypes)`, listing the plain
  types (`Class::of<String>()`, no `const`, no `&`), or with
  `getMethod(name, parameterTypes, qualifier)` between overloads that differ
  only in qualifier. A constructor's types are `SR_CONSTRUCTOR((String, sint), ...)`
  the same way. `MethodInvokeDemo`
  shows both lookups and the refusal of the name alone.

The runnable guide is `ReflectionGuide.cpp`. It demonstrates:

- class and enum registration
- class annotations and member annotations
- field read/write through `Any`
- method invocation through `Any`
- constructor parameters and reflective construction
- generic type descriptors for parameterized values
- registry lookup and assignability checks
- enum constant lookup

The smaller demos beside it each reflect over a class of their own, registered
the same way: `MetadataDemo` (`Author`), `FieldAccessDemo` (`Student`),
`MethodInvokeDemo` (`Assistant`), `ConstructorDemo` (`Contact`) and
`AnnotationsDemo` (`PersonRecord`). Those classes keep public fields because
`SR_FIELD` registers data members; `Person` registers getter/setter pairs with
`SR_PROPERTY` instead.
