#include "test_harness.hpp"
#include "lambda/math/vector3.hpp"

using lambda::math::Vector3;

LAMBDA_TEST("math::Vector3", "arithmetic and dot/cross products") {
    const Vector3 v1{ 1.0f, 2.0f, 3.0f };
    const Vector3 v2{ 4.0f, 5.0f, 6.0f };

    LAMBDA_CHECK((v1 + v2) == Vector3{ 5.0f, 7.0f, 9.0f });
    LAMBDA_CHECK((v1 - v2) == Vector3{ -3.0f, -3.0f, -3.0f });
    LAMBDA_CHECK((-v1) == Vector3{ -1.0f, -2.0f, -3.0f });
    LAMBDA_CHECK((v1 * 2.0f) == Vector3{ 2.0f, 4.0f, 6.0f });
    LAMBDA_CHECK((v1 / 2.0f) == Vector3{ 0.5f, 1.0f, 1.5f });
    LAMBDA_CHECK(v1.dot(v2) == 32.0f);
    LAMBDA_CHECK(v1.cross(v2) == Vector3{ -3.0f, 6.0f, -3.0f });
    LAMBDA_CHECK(v1.length_squared() == 14.0f);
    LAMBDA_CHECK(v1.approximately_equal(Vector3{ 1.0000001f, 2.0f, 3.0f }));
}

LAMBDA_TEST("math::Vector3", "length and normalization") {
    const Vector3 v1{ 1.0f, 2.0f, 3.0f };
    LAMBDA_CHECK(v1.length() > 0.0f);

    const Vector3 direction{ 3.0f, 4.0f, 0.0f };
    LAMBDA_CHECK(direction.normalized().approximately_equal(Vector3{ 0.6f, 0.8f, 0.0f }));
    LAMBDA_CHECK(Vector3{}.normalized() == Vector3{});
    LAMBDA_CHECK_NEAR(direction.normalized().length(), 1.0f, 0.0001f);
}
