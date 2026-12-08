#include <bit>
#include <cmath>
#include <limits>
#include <cstdint>
#include <iostream>

#include "lambda/math/deterministic_math.hpp"

using lambda::math::deterministic_sqrt;

bool check(bool condition, const std::string& message) {
	if (!condition) {
		std::cerr << "FAIL: " << message << "\n";
		return false;
	}
	return true;
}

int main() {
	bool passed = true;
	// Test deterministic_sqrt with various inputs
	passed &= check(deterministic_sqrt(0.0f) == 0.0f, "deterministic_sqrt(0.0f)");
	passed &= check(deterministic_sqrt(1.0f) == 1.0f, "deterministic_sqrt(1.0f)");

	passed &= check(std::fabs(deterministic_sqrt(4.0f) - 2.0f)        < 0.0001F, "deterministic_sqrt(4.0f)");
	passed &= check(std::fabs(deterministic_sqrt(9.0f) - 3.0f)        < 0.0001F, "deterministic_sqrt(9.0f)");
	passed &= check(std::fabs(deterministic_sqrt(2.0f) - 1.41421356F) < 0.0001F, "deterministic_sqrt(2.0f)");

	passed &= check(std::isnan(deterministic_sqrt(-1.0f)), "Negative input returns NaN");
	passed &= check(std::isinf(deterministic_sqrt(std::numeric_limits<float>::infinity())), "Positive infinity preserved.");

	passed &= check(std::isfinite(std::numeric_limits<float>::denorm_min()), "Smallest positive subnormal input.");

	passed &= check(std::bit_cast<uint32_t>(deterministic_sqrt(-0.0f)) == 0x80000000U, "Negative zero returns negative zero");

	const float min_normal = std::numeric_limits<float>::min();
	const float min_normal_result = deterministic_sqrt(min_normal);

	passed &= check(std::isfinite(min_normal_result) && min_normal_result > 0.0f, "Smallest positive normal input returns finite positive result.");
	
	const float max_float = std::numeric_limits<float>::max();
	const float max_result = deterministic_sqrt(max_float);

	passed &= check(std::isfinite(max_result) && max_result > 0.0f, "Largest finite input.");

	passed &= check(std::isnan(deterministic_sqrt(-std::numeric_limits<float>::infinity())), "Negative Infinity.");
	passed &= check(std::isnan(deterministic_sqrt(std::numeric_limits<float>::quiet_NaN())), "Nan Input.");

	if (passed) {
		std::cout << "All tests passed!\n";
	}
	else {
		std::cerr << "Some tests failed.\n";
	}
	return passed ? 0 : 1;
}