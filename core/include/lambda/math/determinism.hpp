#pragma once

namespace lambda::math {
	[[nodiscard]] float deterministic_sqrt(float value) noexcept;

	[[nodiscard]] float deterministic_sin(float radians) noexcept;
	[[nodiscard]] float deterministic_cos(float radians) noexcept;

	[[nodiscard]] float deterministic_atan2(
		float y, 
		float x
	) noexcept;
}