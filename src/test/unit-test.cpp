/*
 * clidemo, a example and test bench for my command line library libcli.
 *
 * Copyright (C) 2027 Julian Friedrich
 *
 * This file is licensed under the MIT License, see LICENSE.txt for
 * details.
 *
 * SPDX-License-Identifier: MIT
 */

#include "unit-test.hpp"
#include <cli/cli.hpp>

/** 
 * Use UNITTEST_DECL(_name_) to declare all test functions, then add them to the 
 * unittestTab with UNITTEST(_name_).
 */
UNITTEST_DECL(history);

/**
 * A table is used to store the test name and the corresponding function pointer 
 * for easy lookup and execution of tests based on user input.
 */
unittest_t unittestTab[] = {
    UNITTEST(history),
    {0, 0}
};

/**
 * The main CLI command for running unit tests.
 * You will not need to touch this, add new tests to the table above and
 * implement them in separate files like src/test/test-history.cpp
 */
CLI_COMMAND(test,
    "runs the unit tests\n"
    "\n"
    "test         lists the available tests\n"
    "test name    runs a single test\n"
    "test all     runs all tests\n") {
    TestRun testRun;

    if (argc > 1) {
        return CLI_USAGE;
    }

    if (argc == 0) {
        ioStream.printf("Available tests:\n");
        for (size_t i = 0; unittestTab[i].name != nullptr; i++) {
            ioStream.printf("  %s\n", unittestTab[i].name);
        }
        return 0;
    }

    CliCommand::exec(ioStream, "info", nullptr, 0);

    ioStream.printf("Running unit tests ...\n\n");

    if (strcmp(argv[0], "all") == 0) {
        for (size_t i = 0; unittestTab[i].name != nullptr; i++) {
            ioStream.printf("=== Running test: %s ===\n", unittestTab[i].name);
            unittestTab[i].pfunc(ioStream, testRun);
        }
    } else {
        bool found = false;
        for (size_t i = 0; unittestTab[i].name != nullptr; i++) {
            if (strcmp(argv[0], unittestTab[i].name) == 0) {
                ioStream.printf("=== Running test: %s ===\n", unittestTab[i].name);
                unittestTab[i].pfunc(ioStream, testRun);
                found = true;
                break;
            }
        }
        if (!found) {
            ioStream.printf("Test '%s' not found. Use 'test all' to run all tests.\n", argv[0]);
            return -1;
        }
    }

    testRun.summary(ioStream);

    return 0;
}
