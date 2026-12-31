#pragma once

#include <stdexcept>

#include "agmath/constants.h"
#include "agmath/utilities.h"

namespace agmath
{

struct Vector2
{
	float x = 0.0f;
	float y = 0.0f;

	static const Vector2 Zero;
	static const Vector2 One;
	static const Vector2 Up;
	static const Vector2 Down;
	static const Vector2 Left;
	static const Vector2 Right;

	const float& operator[](int index) const
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		default: throw std::out_of_range("Invalid Vector2 index!");
		}
	}

	float& operator[](int index)
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		default: throw std::out_of_range("Invalid Vector2 index!");
		}
	}

	constexpr Vector2 operator-() const noexcept
	{
		return Vector2{ -x, -y };
	}

	constexpr Vector2 operator*(float scalar) const noexcept
	{
		return Vector2{ x * scalar, y * scalar };
	}

	constexpr Vector2 operator/(float scalar) const noexcept
	{
		return Vector2{ x / scalar, y / scalar };
	}

	constexpr Vector2 operator+(const Vector2& other) const noexcept
	{
		return Vector2{ x + other.x, y + other.y };
	}

	constexpr Vector2 operator-(const Vector2& other) const noexcept
	{
		return Vector2{ x - other.x, y - other.y };
	}

	constexpr Vector2 operator*(const Vector2& other) const noexcept
	{
		return Vector2{ x * other.x, y * other.y };
	}

	constexpr Vector2 operator/(const Vector2& other) const noexcept
	{
		return Vector2{ x / other.x, y / other.y };
	}

	constexpr Vector2& operator*=(float scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		return *this;
	}

	constexpr Vector2& operator/=(float scalar) noexcept
	{
		x /= scalar;
		y /= scalar;
		return *this;
	}

	constexpr Vector2& operator+=(const Vector2& other) noexcept
	{
		x += other.x;
		y += other.y;
		return *this;
	}

	constexpr Vector2& operator-=(const Vector2& other) noexcept
	{
		x -= other.x;
		y -= other.y;
		return *this;
	}

	constexpr Vector2& operator*=(const Vector2& other) noexcept
	{
		x *= other.x;
		y *= other.y;
		return *this;
	}

	constexpr Vector2& operator/=(const Vector2& other) noexcept
	{
		x /= other.x;
		y /= other.y;
		return *this;
	}

	constexpr bool operator==(const Vector2& other) const noexcept
	{
		return x == other.x && y == other.y;
	}

	constexpr bool operator!=(const Vector2& other) const noexcept
	{
		return !(*this == other);
	}

	friend constexpr Vector2 operator*(float scalar, const Vector2& v) noexcept
	{
		return v * scalar;
	}

	float Length() const noexcept
	{
		return agmath::Sqrt(x * x + y * y);
	}

	constexpr float LengthSquared() const noexcept
	{
		return x * x + y * y;
	}

	void Normalize() noexcept
	{
		*this = GetNormalized();
	}

	Vector2 GetNormalized() const noexcept
	{
		float lenSq = LengthSquared();

		if (lenSq <= agmath::EpsilonSquared)
		{
			return Zero;
		}

		return *this * agmath::InvSqrt(lenSq);
	}

	constexpr bool IsNormalized() const noexcept
	{
		return agmath::IsNearlyEqual(LengthSquared(), 1.0f, agmath::Epsilon);
	}

	constexpr Vector2 GetAbs() const noexcept
	{
		return Vector2{ agmath::Abs(x), agmath::Abs(y) };
	}

	constexpr float GetMin() const noexcept
	{
		return agmath::Min(x, y);
	}

	constexpr float GetMax() const noexcept
	{
		return agmath::Max(x, y);
	}

	constexpr void Set(float newX, float newY) noexcept
	{
		x = newX;
		y = newY;
	}

	constexpr bool IsNearlyEqual(const Vector2& other) const noexcept
	{
		float dx = x - other.x;
		float dy = y - other.y;
		return dx * dx + dy * dy <= agmath::EpsilonSquared;
	}

	constexpr bool IsNearlyZero() const noexcept
	{
		return LengthSquared() <= agmath::EpsilonSquared;
	}
};

inline constexpr Vector2 Vector2::Zero{ 0.0f, 0.0f };
inline constexpr Vector2 Vector2::One{ 1.0f, 1.0f };
inline constexpr Vector2 Vector2::Up{ 0.0f, 1.0f };
inline constexpr Vector2 Vector2::Down{ 0.0f, -1.0f };
inline constexpr Vector2 Vector2::Left{ -1.0f, 0.0f };
inline constexpr Vector2 Vector2::Right{ 1.0f, 0.0f };

inline constexpr float Dot(const Vector2& a, const Vector2& b) noexcept
{
	return a.x * b.x + a.y * b.y;
}

inline constexpr float Cross(const Vector2& a, const Vector2& b) noexcept
{
	return a.x * b.y - a.y * b.x;
}

inline float Distance(const Vector2& a, const Vector2& b) noexcept
{
	return (a - b).Length();
}

inline constexpr float DistanceSquared(const Vector2& a, const Vector2& b) noexcept
{
	return (a - b).LengthSquared();
}

inline constexpr Vector2 Perpendicular(const Vector2& v) noexcept
{
	return Vector2{ -v.y, v.x };
}

inline constexpr Vector2 Reflect(const Vector2& direction, const Vector2& normal) noexcept
{
	float normalLenSq = Dot(normal, normal);

	if (normalLenSq <= agmath::EpsilonSquared)
	{
		return direction;
	}

	return direction - (2.0f * Dot(direction, normal) / normalLenSq) * normal;
}

inline constexpr Vector2 Project(const Vector2& v, const Vector2& normal) noexcept
{
	float normalLenSq = normal.LengthSquared();

	if (normalLenSq <= agmath::EpsilonSquared)
	{
		return Vector2::Zero;
	}

	return normal * (Dot(v, normal) / normalLenSq);
}

inline constexpr Vector2 Min(const Vector2& a, const Vector2& b) noexcept
{
	return Vector2{ agmath::Min(a.x, b.x), agmath::Min(a.y, b.y) };
}

inline constexpr Vector2 Max(const Vector2& a, const Vector2& b) noexcept
{
	return Vector2{ agmath::Max(a.x, b.x), agmath::Max(a.y, b.y) };
}

inline constexpr Vector2 Clamp(const Vector2& v, const Vector2& min, const Vector2& max) noexcept
{
	return Vector2{ agmath::Clamp(v.x, min.x, max.x), agmath::Clamp(v.y, min.y, max.y) };
}

inline Vector2 ClampLength(const Vector2& v, float maxLength) noexcept
{
	float lenSq = v.LengthSquared();

	if (lenSq <= maxLength * maxLength)
	{
		return v;
	}

	return v * (maxLength * agmath::InvSqrt(lenSq));
}

inline float Angle(const Vector2& a, const Vector2& b) noexcept
{
	float lenSqA = a.LengthSquared();
	float lenSqB = b.LengthSquared();

	if (lenSqA <= agmath::EpsilonSquared || lenSqB <= agmath::EpsilonSquared)
	{
		return 0.0f;
	}

	Vector2 na = a * agmath::InvSqrt(lenSqA);
	Vector2 nb = b * agmath::InvSqrt(lenSqB);

	float cross = Cross(na, nb);
	float dot = Dot(na, nb);

	return agmath::Atan2(agmath::Abs(cross), dot) * agmath::Rad2Deg;
}

inline float SignedAngle(const Vector2& a, const Vector2& b) noexcept
{
	float lenSqA = a.LengthSquared();
	float lenSqB = b.LengthSquared();

	if (lenSqA <= agmath::EpsilonSquared || lenSqB <= agmath::EpsilonSquared)
	{
		return 0.0f;
	}

	Vector2 na = a * agmath::InvSqrt(lenSqA);
	Vector2 nb = b * agmath::InvSqrt(lenSqB);

	float cross = Cross(na, nb);
	float dot = Dot(na, nb);

	if (cross == 0.0f && dot < 0.0f)
	{
		return 180.0f;
	}

	return agmath::Atan2(cross, dot) * agmath::Rad2Deg;
}

inline constexpr Vector2 Lerp(const Vector2& a, const Vector2& b, float t) noexcept
{
	return Vector2{ agmath::Lerp(a.x, b.x, t), agmath::Lerp(a.y, b.y, t) };
}

inline constexpr Vector2 LerpUnclamped(const Vector2& a, const Vector2& b, float t) noexcept
{
	return Vector2{ agmath::LerpUnclamped(a.x, b.x, t), agmath::LerpUnclamped(a.y, b.y, t) };
}

inline Vector2 MoveTowards(const Vector2& current, const Vector2& target, float maxDelta) noexcept
{
	Vector2 delta = target - current;
	float dist = delta.Length();

	if (dist == 0.0f || dist <= maxDelta)
	{
		return target;
	}

	return current + delta * (maxDelta / dist);
}

} // namespace agmath
