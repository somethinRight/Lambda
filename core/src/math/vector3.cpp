#include "lambda/math/vector3.hpp"
#include "lambda/math/deterministic_math.hpp"

namespace lambda::math {
	Vector3 Vector3::operator+(const Vector3& rhs) const noexcept {
		return { x + rhs.x, y + rhs.y, z + rhs.z };
	}
	Vector3 Vector3::operator-(const Vector3& rhs) const noexcept {
		return { x - rhs.x, y - rhs.y, z - rhs.z };
	}
	Vector3 Vector3::operator-() const noexcept {
		return { -x, -y, -z };
	}
	Vector3 Vector3::operator*(float scalar) const noexcept {
		return { x * scalar, y * scalar, z * scalar };
	}
	Vector3 Vector3::operator/(float scalar) const noexcept {
		return { x / scalar, y / scalar, z / scalar };
	}

	float Vector3::dot(const Vector3& rhs) const noexcept {
		return x * rhs.x + y * rhs.y + z * rhs.z;
	}
	Vector3 Vector3::cross(const Vector3& rhs) const noexcept {
		return { y * rhs.z - z * rhs.y,
				z * rhs.x - x * rhs.z,
				x * rhs.y - y * rhs.x };
	}

	float Vector3::length_squared() const noexcept {
		return x * x + y * y + z * z;
	}

	bool Vector3::approximately_equal(const Vector3& rhs, float epsilon) const noexcept {
		if (epsilon < 0.0f) {
			return false;
		}

		const float dx = x - rhs.x;
		const float dy = y - rhs.y;
		const float dz = z - rhs.z;

		const float abs_dx = dx < 0.0f ? -dx : dx;
		const float abs_dy = dy < 0.0f ? -dy : dy;
		const float abs_dz = dz < 0.0f ? -dz : dz;

		return abs_dx <= epsilon && abs_dy <= epsilon && abs_dz <= epsilon;
	}

	float Vector3::length() const noexcept {
		return lambda::math::deterministic_sqrt(length_squared());
	}

	Vector3 Vector3::normalized() const noexcept {
		const float len = length();
		if (len == 0.0f) {
			return {};
		}
		return *this / len;
	}
}