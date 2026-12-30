# com::srishticpp::testing::cli -- driving a command-line program under test and
# asserting on its exit status, stdout, and stderr. Every source, the test
# cases included, sits in its package folder com/example/testingcli/; this
# directory is the include root.
srishti_example(TestingCliDemo
                com/example/testingcli/CliTestingExample.cpp
                com/example/testingcli/test_TestingCliExamples.cpp
                com/example/testingcli/test_TestingCliAdvancedExamples.cpp
                )

if(BUILD_TESTING)
  add_test(NAME TestingCliDemo COMMAND TestingCliDemo)
endif()
