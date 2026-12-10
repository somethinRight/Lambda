#include <bit>
#include <limits>
#include <cstdint>
#include <iomanip>
#include <iostream>

#include "lambda/math/determinism.hpp"

using lambda::math::deterministic_sqrt;

int main() {
	constexpr float pi = 3.14159265358979323846F;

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

	const float trig_values[] = {
		0.0f,
		-0.0f,
		pi / 6.0f,
		pi / 4.0f,
		pi / 3.0f,
		pi / 2.0f,
		-pi / 2.0f,
		pi,
		-pi
	};

	const float extended_trig_values[] = {
	2.0f * pi,
	3.0f * pi / 2.0f,
	10.0f * pi,
	100.0f * pi,
	1000.0f * pi,
	100000.0f,
	-100000.0f
	};

	const float atan2_values[][2] = {
		{ 0.0F, 1.0F },
		{ 1.0F, 0.0F },
		{ 0.0F, -1.0F },
		{ -1.0F, 0.0F },
		{ 1.0F, 1.0F },
		{ 1.0F, -1.0F },
		{ -1.0F, -1.0F },
		{ -1.0F, 1.0F },
		{ 2.0F, 2.0F },
		{ 3.0F, 3.0F }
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

	for (float value : trig_values) {
		const auto sin_bits = std::bit_cast<std::uint32_t>(
			lambda::math::deterministic_sin(value)
		);

		const auto cos_bits = std::bit_cast<std::uint32_t>(
			lambda::math::deterministic_cos(value)
		);

		std::cout << "sin: " << std::hex << sin_bits << " cos: " << cos_bits << "\n";
	}

	for (float value : extended_trig_values) {
		const auto sin_bits = std::bit_cast<std::uint32_t>(
			lambda::math::deterministic_sin(value)
		);

		const auto cos_bits = std::bit_cast<std::uint32_t>(
			lambda::math::deterministic_cos(value)
		);

		std::cout << "sin: " << std::hex << sin_bits << " cos: " << cos_bits << "\n";
	}

	for (const auto& value : atan2_values) {
		const auto bits = std::bit_cast<std::uint32_t>(lambda::math::deterministic_atan2(value[0], value[1]));
		std::cout << "atan2: " << std::hex << bits << '\n';
	}

	return 0;
}