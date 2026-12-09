#include <cmath>
#include <iostream>

#include "lambda/math/determinism.hpp"

using namespace lambda::math;

bool check(bool condition, const std::string& message) {
	if (!condition) {
		std::cerr << "FAIL: " << message << "\n";
		return false;
	}
	return true;
}

int main() {
	bool passed = true;

	constexpr float pi = 3.14156265358979323846F;
	constexpr float half_pi = pi / 2.0f;

	passed &= check(std::fabs(deterministic_sin(0.0f)) < 0.00001f, "Sine of Zero");
	passed &= check(std::fabs(deterministic_cos(0.0f) - 1.0f) < 0.00001f, "Cosine of Zero");

	passed &= check(std::fabs(deterministic_sin(half_pi) - 1.0f) < 0.00001f, "Sine of Half Pi");
	passed &= check(std::fabs(deterministic_cos(half_pi)) < 0.00001f, "Cosine of Half Pi");

	passed &= check(std::fabs(deterministic_sin(-half_pi) + 1.0f) < 0.00001f, "Sine of Negative Half Pi");

	passed &= check(std::fabs(deterministic_sin(pi)) < 0.00001f, "Sine of Pi");


	passed &= check(std::fabs(deterministic_cos(pi) + 1.0f) < 0.00001f, "Cosine of Pi");
	passed &= check(std::fabs(deterministic_cos(-pi) + 1.0f) < 0.00001f, "Cosine of Negative Pi");

	if (!passed) {
		return 1;
	}

	std::cout << "PASS: Trigonometry tests\n"
	return 0;
}