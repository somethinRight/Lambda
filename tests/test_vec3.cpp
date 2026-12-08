#include <iostream>

#include "lambda/math/vector3.hpp"

using lambda::math::Vector3;

bool check(bool condition, const std::string& message) {
	if (!condition) {
		std::cerr << "FAIL: " << message << "\n";
		return false;
	}
	return true;
}

int main() {
	bool passed = true;

	const Vector3 v1{ 1.0f, 2.0f, 3.0f };
	const Vector3 v2{ 4.0f, 5.0f, 6.0f };

	passed &= check((v1 + v2) == Vector3{ 5.0f, 7.0f, 9.0f }, "Vector addition");
	passed &= check((v1 - v2) == Vector3{ -3.0f, -3.0f, -3.0f }, "Vector subtraction");
	passed &= check((-v1) == Vector3{ -1.0f, -2.0f, -3.0f }, "Vector negation");
	passed &= check((v1 * 2.0f) == Vector3{ 2.0f, 4.0f, 6.0f }, "Vector scalar multiplication");
	passed &= check((v1 / 2.0f) == Vector3{ 0.5f, 1.0f, 1.5f }, "Vector scalar division");
	passed &= check(v1.dot(v2) == 32.0f, "Vector dot product");
	passed &= check(v1.cross(v2) == Vector3{ -3.0f, 6.0f, -3.0f }, "Vector cross product");
	passed &= check(v1.length_squared() == 14.0f, "Vector length squared");
	passed &= check(v1.approximately_equal(Vector3{ 1.0000001f, 2.0f, 3.0f }), "Vector approximately equal");
	
	passed &= check(v1.length() > 0.0f, "Vector length");
	
	const Vector3 direction = Vector3{ 3.0f, 4.0f, 0.0f };
	passed &= check(direction.normalized().approximately_equal(Vector3{ 0.6f, 0.8f, 0.0f }), "Vector normalization");
	passed &= check(Vector3{}.normalized() == Vector3{}, "Zero vector normalization");

	passed &= check(direction.normalized().length() > 0.9999f and direction.normalized().length() < 1.0001f, "Normalized vector length");

	if (passed) {
		std::cout << "All tests passed!\n";
	} else {
		std::cerr << "Some tests failed.\n";
	}

	return passed ? 0 : 1;
}