# JSON Mapper Guide

This folder is the compact reference for reflection-driven JSON mapping.

Use it as the pattern for JSON-mapped framework classes:

- Keep the ordinary C++ declaration in `Person.hpp`, in its package folder
  (`com/example/json/mapper/`, namespace `com::example::json::mapper`).
- Implement the private `struct Data` holder in `Person.cpp`.
- Put reflection and JSON metadata in `Person.reflect.cpp`, one per type
  (`PersonStatus.reflect.cpp`, `AccessCodeConverter.reflect.cpp`).
- List each `.reflect.cpp` among the program's sources and call
  `srishti_reflection(<target>)` in CMake: the classes register when the
  program loads. Nothing includes a `.reflect.cpp`, so a program includes only
  the class header.
- Use `SR_CONSTRUCTOR((Types...), ...)` with `SA_Param(index, name)` for
  generic parameter names.
- Add `SA_JsonParam(index, name)` only when the JSON constructor name differs
  from the generic parameter name.
- Use `SA_JsonProperty`, `SA_JsonAliasProperty`, `SA_JsonRequiredProperty`,
  `SA_JsonDefaultValueProperty`, `SA_JsonIncludeProperty`, and
  `SA_JsonPropertyIndex` directly on reflected fields or properties.
- A framework `Enum` subclass needs no converter: register its constants with
  `SR_ENUM` and `SR_ENUM_CONSTANT`, and it maps as its constant names; an
  unknown name is a `JsonMappingException`.
- Use `SA_JsonFormatProperty` for built-in date and date-time formatting.
- Use `SA_JsonSerializeProperty` and `SA_JsonDeserializeProperty` with a
  reflected `JsonConverter` when a property needs custom JSON shape.

The runnable guide is `MapperGuide.cpp`. It demonstrates:

- JSON input aliases
- constructor parameter mapping
- required properties and default values
- enum mapping
- property-level include policy
- deterministic serialization order
- date and date-time formatting
- custom property conversion
