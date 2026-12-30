# com::srishticpp::testing -- the unit-test framework: registration, assertions,
# fixtures, and the bundled runner. The example class shows the API; the
# SRISHTI_TEST cases beside it both exercise and document it. Every source,
# the test cases included, sits in its package folder com/example/testing/;
# this directory is the include root.
srishti_example(TestingAssertionsDemo
                com/example/testing/BasicTestingExample.cpp
                com/example/testing/test_TestingCoreExamples.cpp
                com/example/testing/test_TestingCoreAdvancedExamples.cpp
                )

if(BUILD_TESTING)
  add_test(NAME TestingAssertionsDemo COMMAND TestingAssertionsDemo)
endif()
