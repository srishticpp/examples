/*
 * Basic testing-module example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testing/BasicTestingExample.hpp"

#include "com/srishticpp/testing/SrishtiTest.hpp"

using namespace com::example::testing;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;

SRISHTI_TEST(TestingCoreExamples, demonstratesAssertionsAndExpectations) {
   ASSERT_EQ("Srishti testing"_s, BasicTestingExample::greeting());
   ASSERT_TRUE(BasicTestingExample::greeting().startsWith("Srishti"_s));

   EXPECT_FALSE(BasicTestingExample::greeting().isEmpty());
   EXPECT_NE(BasicTestingExample::greeting().indexOf("testing"_s), -1_si);
}

SRISHTI_TEST(TestingCoreExamples, demonstratesAssumptions) {
   Assumptions::assumeTrue(true, "the example is portable"_s);
   ASSERT_TRUE(true);
}

SRISHTI_TEST(TestingCoreExamples, skipsWhenAnAssumptionIsNotMet) {
   Assumptions::assumeTrue(false, "optional service is unavailable"_s);
   Assertions::fail("the body stops at the failed assumption"_s);
}

class TestingCoreExampleFixture : public TestFixture {
protected:
   void beforeEach() override {
      mValue = 41_si;
   }

   void afterEach() override {
      mValue = 0_si;
   }

   sint mValue = 0_si;
};

SRISHTI_TEST_F(TestingCoreExampleFixture, demonstratesFixtureLifecycle) {
   ASSERT_EQ(42_si, mValue + 1_si);
}

SRISHTI_DISABLED_TEST(TestingCoreExamples, demonstratesDisabledRegistration) {
   Assertions::fail("disabled tests do not execute"_s);
}
