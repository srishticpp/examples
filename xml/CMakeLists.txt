# Every example of this module lives in its package tree, com/example/xml/...,
# as a Java class lives in its package; paths here are relative to this
# directory, which srishti_example makes the include root.
srishti_example(XmlParseDemo com/example/xml/ParseDemo.cpp)
srishti_example(XmlBuildDemo com/example/xml/BuildDemo.cpp)
srishti_example(XmlMapperGuide
                com/example/xml/mapper/MapperGuide.cpp
                com/example/xml/mapper/Person.cpp
                com/example/xml/mapper/AccessCodeConverter.cpp
                com/example/xml/mapper/AccessCodeConverter.reflect.cpp
                com/example/xml/mapper/Person.reflect.cpp
                com/example/xml/mapper/PersonStatus.reflect.cpp)
# Each .reflect.cpp holds one class's SR_CLASS or SR_ENUM; srishti_reflection()
# makes it register when the program loads, which is what XmlMapper reads.
srishti_reflection(XmlMapperGuide)
