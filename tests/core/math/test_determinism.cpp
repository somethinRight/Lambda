#include "test_harness.hpp"
#include "lambda/math/determinism.hpp"

#include <cmath>
#include <limits>

using lambda::math::deterministic_sqrt;

LAMBDA_TEST("math::determinism", "deterministic_sqrt basic and exact values") {
    LAMBDA_CHECK(deterministic_sqrt(0.0f) == 0.0f);
    LAMBDA_CHECK(deterministic_sqrt(1.0f) == 1.0f);

    LAMBDA_CHECK_NEAR(deterministic_sqrt(4.0f), 2.0f, 0.0001f);
    LAMBDA_CHECK_NEAR(deterministic_sqrt(9.0f), 3.0f, 0.0001f);
    LAMBDA_CHECK_NEAR(deterministic_sqrt(2.0f), 1.41421356f, 0.0001f);
}

LAMBDA_TEST("math::determinism", "deterministic_sqrt IEEE-754 edge cases") {
    LAMBDA_CHECK(std::isnan(deterministic_sqrt(-1.0f)));
    LAMBDA_CHECK(std::isinf(deterministic_sqrt(std::numeric_limits<float>::infinity())));
    LAMBDA_CHECK(std::isfinite(std::numeric_limits<float>::denorm_min()));

    // Negative zero returns negative zero (-0.0f == 0x80000000)
    LAMBDA_CHECK_BITS(deterministic_sqrt(-0.0f), 0x80000000U);

    const float min_normal = std::numeric_limits<float>::min();
    const float min_normal_result = deterministic_sqrt(min_normal);
    LAMBDA_CHECK(std::isfinite(min_normal_result));
    LAMBDA_CHECK(min_normal_result > 0.0f);

    const float max_float = std::numeric_limits<float>::max();
    const float max_result = deterministic_sqrt(max_float);
    LAMBDA_CHECK(std::isfinite(max_result));
    LAMBDA_CHECK(max_result > 0.0f);

    LAMBDA_CHECK(std::isnan(deterministic_sqrt(-std::numeric_limits<float>::infinity())));
    LAMBDA_CHECK(std::isnan(deterministic_sqrt(std::numeric_limits<float>::quiet_NaN())));
}
