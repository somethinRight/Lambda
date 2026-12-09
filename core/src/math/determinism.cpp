#include "lambda/math/determinism.hpp"

#include <bit>
#include <cstdint>
#include <iostream>

namespace lambda::math {
	float deterministic_sqrt(float value) noexcept {
		std::uint32_t bits = std::bit_cast<std::uint32_t>(value);
		std::uint32_t exponent = bits & 0x7F800000U;
		std::uint32_t mantissa = bits & 0x007FFFFFU;

		const bool negative = (bits & 0x80000000U) != 0U;

		if ((bits&0x7FFFFFFFU) == 0U) {
			return value;
		}

		if (negative) {
			return std::bit_cast<float>(0x7FC00000U);
		}

		if (exponent == 0x7F800000U) {
			if (mantissa == 0U) {
				return value;
			}
			else {
				return std::bit_cast<float>(0x7FC00000U);
			}
		}

		float input = value;
		float scale = 1.0f;

		if (exponent == 0U) {
			input *= 16777216.0f;
			scale *= 0.000244140625f;
		}

		std::uint32_t guess_bits = (std::bit_cast<std::uint32_t>(input) >> 1U) + 0x1FC00000U;
		float guess = std::bit_cast<float>(guess_bits);

		for (int i = 0; i < 8; ++i) {
			guess = 0.5f * (guess + input / guess);
		}

		return guess * scale;
	}

	namespace {
		constexpr float pi      = 3.14159265358979323846F;
		constexpr float half_pi = 1.57079632679489661923F;
		constexpr float quarter_pi = 0.78539816339744830962f;

		constexpr double two_pi         = 6.283185307179586476925286766559;
		constexpr double inverse_two_pi = 0.159154943091895335768883763373;

		const float canonical_nan = std::bit_cast<float>(0x7FC00000U);

		struct SinCos {
			float sin;
			float cos;
		};

		SinCos calculate_sin_cos(float radians) noexcept {
			const std::uint32_t bits = std::bit_cast<std::uint32_t>(radians);
			const std::uint32_t exponent = bits & 0x7F800000U;

			if (exponent == 0x7F800000U || radians > 1000000.0F || radians < -1000000.0F) {
				return { canonical_nan, canonical_nan };
			}

			if ((bits & 0x7FFFFFFFU) == 0U) {
				return { radians, 1.0F };
			}

			const double scaled = static_cast<double>(radians) * inverse_two_pi;
			const auto turns = static_cast<std::int64_t>(scaled + (scaled >= 0.0 ? 0.5 : -0.5));

			const double reduced =
				static_cast<double>(radians) -
				static_cast<double>(turns) * two_pi;

			float x = static_cast<float>(reduced);
			float cosine_sign = 1.0F;

			if (x > half_pi) {
				x = pi - x;
				cosine_sign = -1.0F;
			}
			else if (x < -half_pi) {
				x = -pi - x;
				cosine_sign = -1.0F;
			}

			const float x2 = x * x;

			const float sin_poly = 1.0F + x2 * (
				-1.0F / 6.0F + x2 * (
					1.0F / 120.0F + x2 * (
						-1.0F / 5040.0F + x2 * (
							1.0F / 362880.0F + x2 * (
								1.0F / 39916800.0F + x2 * (
									1.0F / 6227020800.0F
									))))));

			const float cos_poly = 1.0F + x2 * (
				-1.0F / 2.0F + x2 * (
					1.0F / 24.0F + x2 * (
						-1.0F / 720.0F + x2 * (
							1.0F / 40320.0F + x2 * (
								1.0F / 3628800.0F + x2 * (
									1.0F / 479001600.0F
									))))));

			return { x * sin_poly, cosine_sign * cos_poly };
		}
	
		float atan_series(float value) noexcept {
			const float z = value * value;

			return value * (
				1.0F + z * (
					-1.0F / 3.0F + z * (
						1.0F / 5.0F + z * (
							-1.0F / 7.0F + z * (
								1.0F / 9.0F + z * (
									-1.0F / 11.0F + z * (
										1.0F / 13.0F
										)))))));
		}

		float accurate_atan(float value) noexcept {
			constexpr float threshold = 0.41421356237309504880f;

			if (value > threshold) {
				const float reduced = (value - 1.0f) / (value + 1.0f);
				return quarter_pi + atan_series(reduced);
			}
			return atan_series(value);
		}
	}

	float deterministic_sin(float radians) noexcept {
		return calculate_sin_cos(radians).sin;
	}

	float deterministic_cos(float radians) noexcept {
		return calculate_sin_cos(radians).cos;
	}

	float deterministic_atan2(float y, float x) noexcept {
		const std::uint32_t y_bits = std::bit_cast<std::uint32_t>(y);
		const std::uint32_t x_bits = std::bit_cast<std::uint32_t>(x);

		const bool y_neg = (y_bits & 0x80000000U) != 0U;
		const bool x_neg = (x_bits & 0x80000000U) != 0U;

		const std::uint32_t y_abs_bits = y_bits & 0x7FFFFFFFU;
		const std::uint32_t x_abs_bits = x_bits & 0x7FFFFFFFU;

		if ((y_abs_bits & 0x7F800000U) == 0x7F800000U || (x_abs_bits & 0x7F800000U) == 0x7F800000U) {
			return std::bit_cast<float>(0x7FC00000U);
		}

		const float abs_y = std::bit_cast<float>(y_abs_bits);
		const float abs_x = std::bit_cast<float>(x_abs_bits);

		if (abs_y == 0.0f) {
			if (x_neg) {
				return y_neg ? -pi : pi;
			}
			return y;
		}

		if (abs_x == 0.0f) {
			return y_neg ? -half_pi : half_pi;
		}



		const bool steep = abs_y > abs_x;
		const float ratio = steep
			? abs_x / abs_y
			: abs_y / abs_x;

		const float atan_value = accurate_atan(ratio);

		float angle = steep ? half_pi - atan_value : atan_value;

		if (x_neg) {
			angle = y_neg ? -pi + angle : pi - angle;
		}
		else if (y_neg) {
			angle = -angle;
		}

		return angle;
	}
}