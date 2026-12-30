# XML Mapper Guide

This folder mirrors the JSON mapper guide using XML annotations.

Use it as the pattern for XML-mapped framework classes:

- Keep the ordinary C++ declaration in `Person.hpp`.
- Put small enum declarations such as `PersonStatus` in their own header.
- Put custom converters such as `AccessCodeConverter` in their own header and
  source file.
- Implement the private `struct Data` holder in `Person.cpp`.
- Put reflection and XML metadata in `Person.reflect.cpp`, one per type.
- List each `.reflect.cpp` among the program's sources and call
  `srishti_reflection(<target>)` in CMake, so the classes register when the
  program loads; a program includes only the class header
  (`com/example/xml/mapper/Person.hpp`).
- Use `SA_XmlRoot` at class level, then `SA_XmlAttribute`, `SA_XmlElement`,
  `SA_XmlAlias`, `SA_XmlRequired`, `SA_XmlDefaultValue`, and
  `SA_XmlFormat` on reflected fields or properties.
- Use `SA_XmlSerialize` and `SA_XmlDeserialize` with a reflected
  `XmlConverter` when a property needs custom XML text.
- Use `SR_CONSTRUCTOR((Types...), ...)` with `SA_Param(index, name)` for
  generic parameter names and `SA_XmlParam(index, name)` when the XML name
  differs.

The runnable guide is `MapperGuide.cpp`. It demonstrates:

- XML root, attributes, and elements
- XML input aliases
- constructor parameter mapping
- required values and default values
- enum mapping
- repeated elements for collection values
- date and date-time formatting
- custom property conversion
