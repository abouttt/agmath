#pragma once

#include <stdexcept>

#include "agmath/constants.h"
#include "agmath/utilities.h"

namespace agmath
{

struct Vector4
{
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float w = 0.0f;

	static const Vector4 Zero;
	static const Vector4 One;

	const float& operator[](int index) const
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		case 2: return z;
		case 3: return w;
		default: throw std::out_of_range("Invalid Vector4 index!");
		}
	}

	float& operator[](int index)
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		case 2: return z;
		case 3: return w;
		default: throw std::out_of_range("Invalid Vector4 index!");
		}
	}

	constexpr Vector4 operator-() const noexcept
	{
		return Vector4{ -x, -y, -z, -w };
	}

	constexpr Vector4 operator*(float scalar) const noexcept
	{
		return Vector4{ x * scalar, y * scalar, z * scalar, w * scalar };
	}

	constexpr Vector4 operator/(float scalar) const noexcept
	{
		return Vector4{ x / scalar, y / scalar, z / scalar, w / scalar };
	}

	constexpr Vector4 operator+(const Vector4& other) const noexcept
	{
		return Vector4{ x + other.x, y + other.y, z + other.z, w + other.w };
	}

	constexpr Vector4 operator-(const Vector4& other) const noexcept
	{
		return Vector4{ x - other.x, y - other.y, z - other.z, w - other.w };
	}

	constexpr Vector4 operator*(const Vector4& other) const noexcept
	{
		return Vector4{ x * other.x, y * other.y, z * other.z, w * other.w };
	}

	constexpr Vector4 operator/(const Vector4& other) const noexcept
	{
		return Vector4{ x / other.x, y / other.y, z / other.z, w / other.w };
	}

	constexpr Vector4& operator*=(float scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		w *= scalar;
		return *this;
	}

	constexpr Vector4& operator/=(float scalar) noexcept
	{
		x /= scalar;
		y /= scalar;
		z /= scalar;
		w /= scalar;
		return *this;
	}

	constexpr Vector4& operator+=(const Vector4& other) noexcept
	{
		x += other.x;
		y += other.y;
		z += other.z;
		w += other.w;
		return *this;
	}

	constexpr Vector4& operator-=(const Vector4& other) noexcept
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		w -= other.w;
		return *this;
	}

	constexpr Vector4& operator*=(const Vector4& other) noexcept
	{
		x *= other.x;
		y *= other.y;
		z *= other.z;
		w *= other.w;
		return *this;
	}

	constexpr Vector4& operator/=(const Vector4& other) noexcept
	{
		x /= other.x;
		y /= other.y;
		z /= other.z;
		w /= other.w;
		return *this;
	}

	constexpr bool operator==(const Vector4& other) const noexcept
	{
		return x == other.x && y == other.y && z == other.z && w == other.w;
	}

	constexpr bool operator!=(const Vector4& other) const noexcept
	{
		return !(*this == other);
	}

	friend constexpr Vector4 operator*(float scalar, const Vector4& v) noexcept
	{
		return v * scalar;
	}

	float Length() const noexcept
	{
		return agmath::Sqrt(x * x + y * y + z * z + w * w);
	}

	constexpr float LengthSquared() const noexcept
	{
		return x * x + y * y + z * z + w * w;
	}

	void Normalize() noexcept
	{
		*this = GetNormalized();
	}

	Vector4 GetNormalized() const noexcept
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

	constexpr Vector4 GetAbs() const noexcept
	{
		return Vector4{ agmath::Abs(x), agmath::Abs(y), agmath::Abs(z), agmath::Abs(w) };
	}

	constexpr float GetMin() const noexcept
	{
		return agmath::Min(agmath::Min(x, y), agmath::Min(z, w));
	}

	constexpr float GetMax() const noexcept
	{
		return agmath::Max(agmath::Max(x, y), agmath::Max(z, w));
	}

	constexpr void Set(float newX, float newY, float newZ, float newW) noexcept
	{
		x = newX;
		y = newY;
		z = newZ;
		w = newW;
	}

	constexpr bool IsNearlyEqual(const Vector4& other) const noexcept
	{
		float dx = x - other.x;
		float dy = y - other.y;
		float dz = z - other.z;
		float dw = w - other.w;
		return dx * dx + dy * dy + dz * dz + dw * dw <= agmath::EpsilonSquared;
	}

	constexpr bool IsNearlyZero() const noexcept
	{
		return LengthSquared() <= agmath::EpsilonSquared;
	}
};

inline constexpr Vector4 Vector4::Zero{ 0.0f, 0.0f, 0.0f, 0.0f };
inline constexpr Vector4 Vector4::One{ 1.0f, 1.0f, 1.0f, 1.0f };

inline constexpr float Dot(const Vector4& a, const Vector4& b) noexcept
{
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

inline float Distance(const Vector4& a, const Vector4& b) noexcept
{
	return (a - b).Length();
}

inline constexpr float DistanceSquared(const Vector4& a, const Vector4& b) noexcept
{
	return (a - b).LengthSquared();
}

inline constexpr Vector4 Project(const Vector4& v, const Vector4& normal) noexcept
{
	float normalLenSq = normal.LengthSquared();

	if (normalLenSq <= agmath::EpsilonSquared)
	{
		return Vector4::Zero;
	}

	return normal * (Dot(v, normal) / normalLenSq);
}

inline constexpr Vector4 Min(const Vector4& a, const Vector4& b) noexcept
{
	return Vector4{ agmath::Min(a.x, b.x), agmath::Min(a.y, b.y), agmath::Min(a.z, b.z), agmath::Min(a.w, b.w) };
}

inline constexpr Vector4 Max(const Vector4& a, const Vector4& b) noexcept
{
	return Vector4{ agmath::Max(a.x, b.x), agmath::Max(a.y, b.y), agmath::Max(a.z, b.z), agmath::Max(a.w, b.w) };
}

inline constexpr Vector4 Clamp(const Vector4& v, const Vector4& min, const Vector4& max) noexcept
{
	return Vector4{ agmath::Clamp(v.x, min.x, max.x), agmath::Clamp(v.y, min.y, max.y), agmath::Clamp(v.z, min.z, max.z), agmath::Clamp(v.w, min.w, max.w) };
}

inline Vector4 ClampLength(const Vector4& v, float maxLength) noexcept
{
	float lenSq = v.LengthSquared();

	if (lenSq <= maxLength * maxLength)
	{
		return v;
	}

	return v * (maxLength * agmath::InvSqrt(lenSq));
}

inline constexpr Vector4 Lerp(const Vector4& a, const Vector4& b, float t) noexcept
{
	return Vector4{ agmath::Lerp(a.x, b.x, t), agmath::Lerp(a.y, b.y, t), agmath::Lerp(a.z, b.z, t), agmath::Lerp(a.w, b.w, t) };
}

inline constexpr Vector4 LerpUnclamped(const Vector4& a, const Vector4& b, float t) noexcept
{
	return Vector4{ agmath::LerpUnclamped(a.x, b.x, t), agmath::LerpUnclamped(a.y, b.y, t), agmath::LerpUnclamped(a.z, b.z, t), agmath::LerpUnclamped(a.w, b.w, t) };
}

inline Vector4 MoveTowards(const Vector4& current, const Vector4& target, float maxDelta) noexcept
{
	Vector4 delta = target - current;
	float dist = delta.Length();

	if (dist == 0.0f || dist <= maxDelta)
	{
		return target;
	}

	return current + delta * (maxDelta / dist);
}

} // namespace agmath
