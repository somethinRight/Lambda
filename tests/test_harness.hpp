#pragma once

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <bit>
#include <cstdint>

#define LAMBDA_TEST(suite_name, test_name) \
    TEST_CASE(suite_name "::" test_name, "[" suite_name "]")

#define LAMBDA_CHECK(...) \
    REQUIRE((__VA_ARGS__))

#define LAMBDA_EXPAND(x) x
#define LAMBDA_CHECK_NEAR_2(actual, expected) \
    REQUIRE_THAT((actual), Catch::Matchers::WithinAbs((expected), 0.00001f))
#define LAMBDA_CHECK_NEAR_3(actual, expected, tolerance) \
    REQUIRE_THAT((actual), Catch::Matchers::WithinAbs((expected), (tolerance)))

#define LAMBDA_GET_NEAR_MACRO(_1, _2, _3, NAME, ...) NAME
#define LAMBDA_CHECK_NEAR(...) \
    LAMBDA_EXPAND(LAMBDA_GET_NEAR_MACRO(__VA_ARGS__, LAMBDA_CHECK_NEAR_3, LAMBDA_CHECK_NEAR_2)(__VA_ARGS__))

#define LAMBDA_CHECK_BITS(actual, expected_bits) \
    REQUIRE(std::bit_cast<std::uint32_t>(static_cast<float>(actual)) == static_cast<std::uint32_t>(expected_bits))
