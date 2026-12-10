#include "test_harness.hpp"
#include "lambda/core.hpp"

LAMBDA_TEST("core", "Lambda core version test") {
    LAMBDA_CHECK(lambda::version() == 1);
}