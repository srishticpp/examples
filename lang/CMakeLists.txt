# com::srishticpp::lang -- the language-level foundation every other module
# builds on: String, boxed primitives, Object identity, exceptions, Optional,
# and runtime reflection.
#
# Every example lives in its package tree, com/example/lang/..., as a Java
# class lives in its package; paths here are relative to this directory, which
# srishti_example makes the include root.
srishti_example(LangHelloDemo                  com/example/lang/basics/HelloDemo.cpp)
srishti_example(LangStringDemo                 com/example/lang/basics/StringDemo.cpp)
srishti_example(LangStringBuilderDemo          com/example/lang/basics/StringBuilderDemo.cpp)
srishti_example(LangBoxedPrimitivesDemo        com/example/lang/basics/BoxedPrimitivesDemo.cpp)
srishti_example(LangObjectDemo                 com/example/lang/basics/ObjectDemo.cpp
                                               com/example/lang/basics/Point.cpp)
srishti_example(LangExceptionsDemo             com/example/lang/basics/ExceptionsDemo.cpp)
srishti_example(LangOptionalDemo               com/example/lang/basics/OptionalDemo.cpp)
srishti_example(LangBigDecimalDemo             com/example/lang/numbers/BigDecimalDemo.cpp)
srishti_example(LangBigIntegerDemo             com/example/lang/numbers/BigIntegerDemo.cpp)

# A reflected class's SR_CLASS (or an enum's SR_ENUM) is in its .reflect.cpp,
# listed among the program's sources. srishti_reflection() compiles the target
# so that each registers when the program loads; nothing includes a .reflect.cpp.
srishti_example(LangReflectionMetadataDemo     com/example/lang/reflection/MetadataDemo.cpp
                                               com/example/lang/reflection/Author.cpp
                                               com/example/lang/reflection/Author.reflect.cpp)
srishti_reflection(LangReflectionMetadataDemo)
srishti_example(LangReflectionFieldAccessDemo  com/example/lang/reflection/FieldAccessDemo.cpp
                                               com/example/lang/reflection/Student.reflect.cpp)
srishti_reflection(LangReflectionFieldAccessDemo)
srishti_example(LangReflectionMethodInvokeDemo com/example/lang/reflection/MethodInvokeDemo.cpp
                                               com/example/lang/reflection/Assistant.cpp
                                               com/example/lang/reflection/Assistant.reflect.cpp)
srishti_reflection(LangReflectionMethodInvokeDemo)
srishti_example(LangReflectionConstructorDemo  com/example/lang/reflection/ConstructorDemo.cpp
                                               com/example/lang/reflection/Contact.cpp
                                               com/example/lang/reflection/Contact.reflect.cpp)
srishti_reflection(LangReflectionConstructorDemo)
srishti_example(LangReflectionAnnotationsDemo  com/example/lang/reflection/AnnotationsDemo.cpp
                                               com/example/lang/reflection/PersonRecord.reflect.cpp)
srishti_reflection(LangReflectionAnnotationsDemo)
srishti_example(LangReflectionGuideDemo        com/example/lang/reflection/ReflectionGuide.cpp
                                               com/example/lang/reflection/Person.cpp
                                               com/example/lang/reflection/Person.reflect.cpp
                                               com/example/lang/reflection/PersonStatus.reflect.cpp)
srishti_reflection(LangReflectionGuideDemo)
