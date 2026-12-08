#include <bit>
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
		0.125f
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