#include "lambda/math/determinism.hpp"

#include <bit>
#include <cstdint>

namespace lambda::math {
	float deterministic_sqrt(float value) noexcept {
		uint32_t bits = std::bit_cast<uint32_t>(value);
		uint32_t exponent = bits & 0x7F800000U;
		uint32_t mantissa = bits & 0x007FFFFFU;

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

		uint32_t guess_bits = (std::bit_cast<uint32_t>(input) >> 1U) + 0x1FC00000U;
		float guess = std::bit_cast<float>(guess_bits);

		for (int i = 0; i < 8; ++i) {
			guess = 0.5f * (guess + input / guess);
		}

		return guess * scale;
	}

	namespace {
		constexpr float pi      = 3.14159265358979323846F;
		constexpr float half_pi = 1.57079632679489661923F;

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
	}

	float deterministic_sin(float radians) noexcept {
		return calculate_sin_cos(radians).sin;
	}

	float deterministic_cos(float radians) noexcept {
		return calculate_sin_cos(radians).cos;
	}
}