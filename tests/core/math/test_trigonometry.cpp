#include "test_harness.hpp"
#include "lambda/math/determinism.hpp"

#include <cmath>
#include <limits>

using namespace lambda::math;

LAMBDA_TEST("math::trigonometry", "sin and cos standard angles and quadrants") {
    constexpr float pi = 3.14159265358979323846F;
    constexpr float half_pi = pi / 2.0F;

    // Basic values
    LAMBDA_CHECK_NEAR(deterministic_sin(0.0F), 0.0F);
    LAMBDA_CHECK_NEAR(deterministic_cos(0.0F), 1.0F);

    // Standard angles
    LAMBDA_CHECK_NEAR(deterministic_sin(pi / 6.0F), 0.5F);
    LAMBDA_CHECK_NEAR(deterministic_cos(pi / 3.0F), 0.5F);
    LAMBDA_CHECK_NEAR(deterministic_sin(pi / 4.0F), 0.70710678F);
    LAMBDA_CHECK_NEAR(deterministic_cos(pi / 4.0F), 0.70710678F);

    // Quadrant boundaries
    LAMBDA_CHECK_NEAR(deterministic_sin(half_pi), 1.0F);
    LAMBDA_CHECK_NEAR(deterministic_cos(half_pi), 0.0F, 0.0001F);

    LAMBDA_CHECK_NEAR(deterministic_sin(-half_pi), -1.0F);
    LAMBDA_CHECK_NEAR(deterministic_cos(-half_pi), 0.0F, 0.0001F);

    LAMBDA_CHECK_NEAR(deterministic_sin(pi), 0.0F);
    LAMBDA_CHECK_NEAR(deterministic_cos(pi), -1.0F);

    LAMBDA_CHECK_NEAR(deterministic_sin(-pi), 0.0F);
    LAMBDA_CHECK_NEAR(deterministic_cos(-pi), -1.0F);
}

LAMBDA_TEST("math::trigonometry", "sin and cos multi-rotation range reduction") {
    constexpr float pi = 3.14159265358979323846F;

    LAMBDA_CHECK_NEAR(deterministic_sin(2.0F * pi), 0.0F, 0.0001F);
    LAMBDA_CHECK_NEAR(deterministic_cos(2.0F * pi), 1.0F, 0.0001F);

    LAMBDA_CHECK_NEAR(deterministic_sin(3.0F * pi / 2.0F), -1.0F, 0.0001F);
    LAMBDA_CHECK_NEAR(deterministic_cos(3.0F * pi / 2.0F), 0.0F, 0.0001F);

    LAMBDA_CHECK_NEAR(deterministic_sin(10.0F * pi), 0.0F, 0.0001F);
    LAMBDA_CHECK_NEAR(deterministic_cos(10.0F * pi), 1.0F, 0.0001F);
}

LAMBDA_TEST("math::trigonometry", "sin and cos invalid and out-of-range inputs") {
    const float infinity = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();

    LAMBDA_CHECK(std::isnan(deterministic_sin(infinity)));
    LAMBDA_CHECK(std::isnan(deterministic_cos(infinity)));

    LAMBDA_CHECK(std::isnan(deterministic_sin(nan)));
    LAMBDA_CHECK(std::isnan(deterministic_cos(nan)));

    LAMBDA_CHECK(std::isnan(deterministic_sin(1000001.0F)));
    LAMBDA_CHECK(std::isnan(deterministic_cos(-1000001.0F)));
}
