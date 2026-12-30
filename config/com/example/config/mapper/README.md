# Config Mapper Guide

This example shows one reflected settings class bound from three config source
formats:

- Java-style `Properties` with dotted keys such as `app.host`
- JSON through `JsonConfigSource`
- XML through `XmlConfigSource`

`ApplicationSettings.reflect.cpp` is the important file. It keeps reflection
metadata out of the class declaration, registers the class when the program
loads (the target lists it and calls `srishti_reflection()`), and annotates
setter methods with `SA_ConfigSetter`, `SA_ConfigRequired`, and `SA_ConfigDefault`. The same
reflection block also carries JSON/XML naming annotations as package metadata,
so the source-specific names are visible from the runtime reflection facade.

Build and run:

```sh
cmake -S examples -B build/examples -DSrishti_DIR=<sdk-version>/macos/cmake
cmake --build build/examples --target ConfigMapperGuide
build/examples/config/ConfigMapperGuide
```
