# com::srishticpp::testing::http -- in-process and live HTTP testing: stand up a
# handler, issue requests, and assert on status, headers, and body. Every
# source, the test cases included, sits in its package folder
# com/example/testinghttp/; this directory is the include root.
srishti_example(TestingHttpDemo
                com/example/testinghttp/HttpTestingExample.cpp
                com/example/testinghttp/ExampleHttpHandler.cpp
                com/example/testinghttp/test_TestingHttpExamples.cpp
                com/example/testinghttp/test_TestingHttpAdvancedExamples.cpp
                )

if(BUILD_TESTING)
  add_test(NAME TestingHttpDemo COMMAND TestingHttpDemo)
endif()
