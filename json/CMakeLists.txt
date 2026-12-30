# Every example of this module lives in its package tree, com/example/json/...,
# as a Java class lives in its package; paths here are relative to this
# directory, which srishti_example makes the include root.
srishti_example(JsonParseDemo com/example/json/ParseDemo.cpp)
srishti_example(JsonBuildDemo com/example/json/BuildDemo.cpp)
srishti_example(JsonMapperGuide
                com/example/json/mapper/MapperGuide.cpp
                com/example/json/mapper/Person.cpp
                com/example/json/mapper/AccessCodeConverter.cpp
                com/example/json/mapper/AccessCodeConverter.reflect.cpp
                com/example/json/mapper/Person.reflect.cpp
                com/example/json/mapper/PersonStatus.reflect.cpp)
# Each .reflect.cpp holds one class's SR_CLASS or SR_ENUM; srishti_reflection()
# makes it register when the program loads, which is what JsonMapper reads.
srishti_reflection(JsonMapperGuide)
