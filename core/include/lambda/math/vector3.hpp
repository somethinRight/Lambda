#pragma once

namespace lambda::math {
    struct Vector3 {
        float x{ 0.0f }, y{ 0.0f }, z{ 0.0f };

        [[nodiscard]] Vector3 operator+(const Vector3& rhs) const noexcept;
        [[nodiscard]] Vector3 operator-(const Vector3& rhs) const noexcept;
        [[nodiscard]] Vector3 operator-() const noexcept;

        [[nodiscard]] Vector3 operator*(float scalar) const noexcept;
        [[nodiscard]] Vector3 operator/(float scalar) const noexcept;

        [[nodiscard]] bool operator==(const Vector3& rhs) const noexcept = default;
        [[nodiscard]] bool approximately_equal(const Vector3& rhs, float epsilon = 1e-6f) const noexcept;

        [[nodiscard]] float dot(const Vector3& rhs) const noexcept;
        [[nodiscard]] Vector3 cross(const Vector3& rhs) const noexcept;

        [[nodiscard]] float length_squared() const noexcept;

        [[nodiscard]] float length() const noexcept;
        [[nodiscard]] Vector3 normalized() const noexcept;
    };
}