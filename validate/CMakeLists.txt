# com::srishticpp::validate -- stateless syntax and value validators. The checks
# never contact DNS, open files, authenticate users, or confirm that an external
# resource exists: they answer "is this well formed?" and nothing more.
#
# Every example lives in its package tree, com/example/validate/...; paths here
# are relative to this directory, which srishti_example makes the include root.
srishti_example(ValidateIdentityDemo
                com/example/validate/identity/IdentityValidationDemo.cpp)
srishti_example(ValidateStructuredDataDemo
                com/example/validate/structured/StructuredDataValidationDemo.cpp)

# The smoke test keeps the framework's test layout (test/src/test_*.cpp) and
# reads its inputs from com/example/validate/ValidationSamples.hpp.
if(BUILD_TESTING)
  srishti_example(runsrishticppvalidateExamplesTests
                  test/src/test_ValidationExamples.cpp)
  add_test(NAME runsrishticppvalidateExamplesTests
           COMMAND runsrishticppvalidateExamplesTests)
endif()
