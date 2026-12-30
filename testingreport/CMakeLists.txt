# com::srishticpp::testing::report -- machine-readable test reports (JUnit XML)
# for CI ingestion. Every source, the test cases included, sits in its package
# folder com/example/testingreport/; this directory is the include root.
srishti_example(TestingReportDemo
                com/example/testingreport/ReportingExample.cpp
                com/example/testingreport/test_TestingReportExamples.cpp
                com/example/testingreport/test_TestingReportAdvancedExamples.cpp
                )

if(BUILD_TESTING)
  add_test(NAME TestingReportDemo COMMAND TestingReportDemo)
endif()
