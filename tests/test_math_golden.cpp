#include <bit>
#include <limits>
#include <cstdint>
#include <iomanip>
#include <iostream>

#include "lambda/math/deterministic_math.hpp"

using lambda::math::deterministic_sqrt;

int main() {
	constexpr float inputs[] = {
		0.0f,
		1.0f,
		2.0f,
		4.0f,
		9.0f,
		16.0f,
		100.0f,
		0.25f,
		0.50f,
		0.125f,
		0.000001F,
		0.0001F,
		123.456,
		std::numeric_limits<float>::min(),
		std::numeric_limits<float>::max(),
		std::numeric_limits<float>::denorm_min()
	};

	for (const float input : inputs) {
		const float result = deterministic_sqrt(input);
		const uint32_t bits = std::bit_cast<uint32_t>(result);

		std::cout
			<< std::hex
			<< std::setfill('0')
			<< std::setw(8)
			<< bits
			<< '\n';
	}

	return 0;
}