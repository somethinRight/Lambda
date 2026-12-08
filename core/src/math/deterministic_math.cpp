#include "lambda/math/deterministic_math.hpp"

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
}