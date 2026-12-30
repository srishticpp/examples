# com::srishticpp::context -- the application context: bean registration,
# constructor injection driven by reflection, scopes, and lifecycle callbacks.
# Every example lives in its package tree, com/example/context/...; paths here
# are relative to this directory, which srishti_example makes the include root.
# Each bean's SR_CLASS is in its .reflect.cpp, one of the program's sources;
# srishti_reflection() makes it register when the program loads.
srishti_example(ContextDependencyInjectionDemo
                com/example/context/DependencyInjectionDemo.cpp
                com/example/context/Repository.cpp
                com/example/context/Repository.reflect.cpp
                com/example/context/Service.cpp
                com/example/context/Service.reflect.cpp)
srishti_reflection(ContextDependencyInjectionDemo)
srishti_example(ContextBeanLifecycleDemo
                com/example/context/BeanLifecycleDemo.cpp
                com/example/context/Connection.cpp
                com/example/context/Connection.reflect.cpp)
srishti_reflection(ContextBeanLifecycleDemo)
