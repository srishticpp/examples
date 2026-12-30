/*
 * Srishti linked-test command-line example implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingcli/CliTestingExample.hpp"

#include "com/srishticpp/testing/cli/TestCommandLineRunner.hpp"

namespace com::example::testingcli {
using namespace com::srishticpp::testing::cli;

String CliTestingExample::usage() {
   return(TestCommandLineRunner::usage());
}

sint CliTestingExample::run(const Array<String>& arguments) {
   return(TestCommandLineRunner::run(arguments));
}
} // namespace com::example::testingcli
