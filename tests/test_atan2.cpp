#include "lambda/math/determinism.hpp"

#include <bit>
#include <cstdint>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

using namespace lambda::math;

namespace {
	int total = 0;
	int failed = 0;

	void check_near(
		const std::string& name,
		float actual,
		float expected,
		float tolerance = 0.00001f) 
	{
		
		++total;

		const float error = std::fabs(actual - expected);
		const bool ok = error < tolerance;

		if (!ok) {
			++failed;
		}

		std::cout << (ok ? "[PASS] " : "[FAIL] ") << name
			<< std::setprecision(9)
			<< " | actual=" << actual
			<< " | expected=" << expected
			<< " | error=" << error
			<< " | tolerance=" << tolerance
			<< '\n';
	}
}

int main() {
	constexpr float pi         = 3.14159265358979323846F;
	constexpr float half_pi    = pi / 2.0f;
	constexpr float quarter_pi = half_pi / 2.0f;

	check_near("atan2( 0, 1)", deterministic_atan2( 0.0f, 1.0f), 0.0f);
	check_near("atan2( 1, 0)", deterministic_atan2 (1.0f, 0.0f), half_pi);

	check_near("atan2( 0,-1)", deterministic_atan2( 0.0f,-1.0f), pi);
	check_near("atan2(-1, 0)", deterministic_atan2(-1.0f, 0.0f), -half_pi);

	check_near("atan2(1, 1)", deterministic_atan2( 1.0f, 1.0f), quarter_pi);
	check_near("atan2(1,-1)", deterministic_atan2( 1.0f,-1.0f), 3.0f * quarter_pi);

	check_near("atan2(-1,-1)", deterministic_atan2(-1.0f,-1.0f),-3.0f * quarter_pi);
	check_near("atan2(-1, 1)", deterministic_atan2(-1.0F, 1.0F), -quarter_pi);

	check_near("atan2( 2, 2)", deterministic_atan2( 2.0f, 2.0f), quarter_pi);
	check_near("atan2( 3, 3)", deterministic_atan2( 3.0f, 3.0f), quarter_pi);

	check_near("atan2(+0,+1)", deterministic_atan2( 0.0f, 1.0f), 0.0f);
	check_near("atan2(-0,+1)", deterministic_atan2(-0.0F, 1.0F), -0.0f);

	check_near("atan2(+0,-1)", deterministic_atan2( 0.0f,-1.0f), pi);
	check_near("atan2(-0,-1)", deterministic_atan2(-0.0f,-1.0f), -pi);

	const float negative_zero = deterministic_atan2(-0.0f, 1.0f);
	if (std::bit_cast<std::uint32_t>(negative_zero) != 0x80000000U) {
		std::cerr << "[FAIL] atan2 must preserve negative zero.\n";
		return 1;
	}

	const float infinity = std::numeric_limits<float>::infinity();
	const float nan = std::numeric_limits<float>::quiet_NaN();

	if (!std::isnan(deterministic_atan2(infinity, 1.0f))) { return 1; }
	if (!std::isnan(deterministic_atan2(1.0f, nan))) { return 1; }

	std::cout << "\n" << (total - failed) << "/" << total << " tests passed\n";

	return failed == 0 ? 0 : 1;
}