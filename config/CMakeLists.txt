# Every example of this module lives in its package tree, com/example/config/...,
# as a Java class lives in its package; paths here are relative to this
# directory, which srishti_example makes the include root.
srishti_example(ConfigJsonDemo com/example/config/JsonConfigDemo.cpp)
srishti_example(ConfigPropertiesDemo com/example/config/PropertiesDemo.cpp)
srishti_example(ConfigEnvPlaceholderDemo com/example/config/EnvPlaceholderDemo.cpp)
# The mapper guide's classes register through reflection: each .reflect.cpp is
# one of the program's sources, and srishti_reflection() makes its SR_CLASS and
# SR_ENUM register when the program loads.
srishti_example(ConfigMapperGuide
                com/example/config/mapper/MapperGuide.cpp
                com/example/config/mapper/ApplicationSettings.cpp
                com/example/config/mapper/ApplicationSettings.reflect.cpp
                com/example/config/mapper/DeploymentProfile.reflect.cpp)
srishti_reflection(ConfigMapperGuide)
