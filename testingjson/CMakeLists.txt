# com::srishticpp::testing::json -- structural JSON assertions: compare
# documents regardless of member order, and assert on JSON paths. Every
# source, the test cases included, sits in its package folder
# com/example/testingjson/; this directory is the include root.
srishti_example(TestingJsonAssertionsDemo
                com/example/testingjson/JsonTestingExample.cpp
                com/example/testingjson/test_TestingJsonExamples.cpp
                com/example/testingjson/test_TestingJsonAdvancedExamples.cpp
                )

if(BUILD_TESTING)
  add_test(NAME TestingJsonAssertionsDemo COMMAND TestingJsonAssertionsDemo)
endif()
