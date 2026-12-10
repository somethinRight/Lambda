#include "test_harness.hpp"
#include "lambda/math/determinism.hpp"
#include <cmath>
#include <limits>

using namespace lambda::math;

LAMBDA_TEST("math::atan2", "cardinal and quadrant angles") {
    constexpr float pi = 3.14159265358979323846F;
    constexpr float half_pi = pi / 2.0f;
    constexpr float quarter_pi = half_pi / 2.0f;

    LAMBDA_CHECK_NEAR(deterministic_atan2(0.0f, 1.0f), 0.0f);
    LAMBDA_CHECK_NEAR(deterministic_atan2(1.0f, 0.0f), half_pi);
    LAMBDA_CHECK_NEAR(deterministic_atan2(0.0f, -1.0f), pi);
    LAMBDA_CHECK_NEAR(deterministic_atan2(-1.0f, 0.0f), -half_pi);

    LAMBDA_CHECK_NEAR(deterministic_atan2(1.0f, 1.0f), quarter_pi);
    LAMBDA_CHECK_NEAR(deterministic_atan2(1.0f, -1.0f), 3.0f * quarter_pi);
    LAMBDA_CHECK_NEAR(deterministic_atan2(-1.0f, -1.0f), -3.0f * quarter_pi);
    LAMBDA_CHECK_NEAR(deterministic_atan2(-1.0f, 1.0f), -quarter_pi);

    LAMBDA_CHECK_NEAR(deterministic_atan2(2.0f, 2.0f), quarter_pi);
    LAMBDA_CHECK_NEAR(deterministic_atan2(3.0f, 3.0f), quarter_pi);
}

LAMBDA_TEST("math::atan2", "signed zero and special IEEE values") {
    constexpr float pi = 3.14159265358979323846F;

    LAMBDA_CHECK_NEAR(deterministic_atan2(0.0f, 1.0f), 0.0f);
    LAMBDA_CHECK_NEAR(deterministic_atan2(-0.0f, 1.0f), -0.0f);
    LAMBDA_CHECK_NEAR(deterministic_atan2(0.0f, -1.0f), pi);
    LAMBDA_CHECK_NEAR(deterministic_atan2(-0.0f, -1.0f), -pi);

    LAMBDA_CHECK_BITS(deterministic_atan2(-0.0f, 1.0f), 0x80000000U);

    const float infinity = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    LAMBDA_CHECK(std::isnan(deterministic_atan2(infinity, 1.0f)));
    LAMBDA_CHECK(std::isnan(deterministic_atan2(1.0f, nan)));
}
