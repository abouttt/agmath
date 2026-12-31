#pragma once

#include <stdexcept>

#include "agmath/constants.h"
#include "agmath/utilities.h"

namespace agmath
{

struct Vector3
{
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;

	static const Vector3 Zero;
	static const Vector3 One;
	static const Vector3 Up;
	static const Vector3 Down;
	static const Vector3 Left;
	static const Vector3 Right;
	static const Vector3 Forward;
	static const Vector3 Back;

	const float& operator[](int index) const
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		case 2: return z;
		default: throw std::out_of_range("Invalid Vector3 index!");
		}
	}

	float& operator[](int index)
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		case 2: return z;
		default: throw std::out_of_range("Invalid Vector3 index!");
		}
	}

	constexpr Vector3 operator-() const noexcept
	{
		return Vector3{ -x, -y, -z };
	}

	constexpr Vector3 operator*(float scalar) const noexcept
	{
		return Vector3{ x * scalar, y * scalar, z * scalar };
	}

	constexpr Vector3 operator/(float scalar) const noexcept
	{
		return Vector3{ x / scalar, y / scalar, z / scalar };
	}

	constexpr Vector3 operator+(const Vector3& other) const noexcept
	{
		return Vector3{ x + other.x, y + other.y, z + other.z };
	}

	constexpr Vector3 operator-(const Vector3& other) const noexcept
	{
		return Vector3{ x - other.x, y - other.y, z - other.z };
	}

	constexpr Vector3 operator*(const Vector3& other) const noexcept
	{
		return Vector3{ x * other.x, y * other.y, z * other.z };
	}

	constexpr Vector3 operator/(const Vector3& other) const noexcept
	{
		return Vector3{ x / other.x, y / other.y, z / other.z };
	}

	constexpr Vector3& operator*=(float scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		return *this;
	}

	constexpr Vector3& operator/=(float scalar) noexcept
	{
		x /= scalar;
		y /= scalar;
		z /= scalar;
		return *this;
	}

	constexpr Vector3& operator+=(const Vector3& other) noexcept
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}

	constexpr Vector3& operator-=(const Vector3& other) noexcept
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}

	constexpr Vector3& operator*=(const Vector3& other) noexcept
	{
		x *= other.x;
		y *= other.y;
		z *= other.z;
		return *this;
	}

	constexpr Vector3& operator/=(const Vector3& other) noexcept
	{
		x /= other.x;
		y /= other.y;
		z /= other.z;
		return *this;
	}

	constexpr bool operator==(const Vector3& other) const noexcept
	{
		return x == other.x && y == other.y && z == other.z;
	}

	constexpr bool operator!=(const Vector3& other) const noexcept
	{
		return !(*this == other);
	}

	friend constexpr Vector3 operator*(float scalar, const Vector3& v) noexcept
	{
		return v * scalar;
	}

	float Length() const noexcept
	{
		return agmath::Sqrt(x * x + y * y + z * z);
	}

	constexpr float LengthSquared() const noexcept
	{
		return x * x + y * y + z * z;
	}

	void Normalize() noexcept
	{
		*this = GetNormalized();
	}

	Vector3 GetNormalized() const noexcept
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

	constexpr Vector3 GetAbs() const noexcept
	{
		return Vector3{ agmath::Abs(x), agmath::Abs(y), agmath::Abs(z) };
	}

	constexpr float GetMin() const noexcept
	{
		return agmath::Min3(x, y, z);
	}

	constexpr float GetMax() const noexcept
	{
		return agmath::Max3(x, y, z);
	}

	constexpr void Set(float newX, float newY, float newZ) noexcept
	{
		x = newX;
		y = newY;
		z = newZ;
	}

	constexpr bool IsNearlyEqual(const Vector3& other) const noexcept
	{
		float dx = x - other.x;
		float dy = y - other.y;
		float dz = z - other.z;
		return dx * dx + dy * dy + dz * dz <= agmath::EpsilonSquared;
	}

	constexpr bool IsNearlyZero() const noexcept
	{
		return LengthSquared() <= agmath::EpsilonSquared;
	}
};

inline constexpr Vector3 Vector3::Zero{ 0.0f, 0.0f, 0.0f };
inline constexpr Vector3 Vector3::One{ 1.0f, 1.0f, 1.0f };
inline constexpr Vector3 Vector3::Up{ 0.0f, 1.0f, 0.0f };
inline constexpr Vector3 Vector3::Down{ 0.0f, -1.0f, 0.0f };
inline constexpr Vector3 Vector3::Left{ -1.0f, 0.0f, 0.0f };
inline constexpr Vector3 Vector3::Right{ 1.0f, 0.0f, 0.0f };
inline constexpr Vector3 Vector3::Forward{ 0.0f, 0.0f, 1.0f };
inline constexpr Vector3 Vector3::Back{ 0.0f, 0.0f, -1.0f };

inline constexpr float Dot(const Vector3& a, const Vector3& b) noexcept
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr Vector3 Cross(const Vector3& a, const Vector3& b) noexcept
{
	return Vector3{ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
}

inline float Distance(const Vector3& a, const Vector3& b) noexcept
{
	return (a - b).Length();
}

inline constexpr float DistanceSquared(const Vector3& a, const Vector3& b) noexcept
{
	return (a - b).LengthSquared();
}

inline constexpr Vector3 Reflect(const Vector3& direction, const Vector3& normal) noexcept
{
	float normalLenSq = Dot(normal, normal);

	if (normalLenSq <= agmath::EpsilonSquared)
	{
		return direction;
	}

	return direction - (2.0f * Dot(direction, normal) / normalLenSq) * normal;
}

inline constexpr Vector3 Project(const Vector3& v, const Vector3& normal) noexcept
{
	float normalLenSq = normal.LengthSquared();

	if (normalLenSq <= agmath::EpsilonSquared)
	{
		return Vector3::Zero;
	}

	return normal * (Dot(v, normal) / normalLenSq);
}

inline constexpr Vector3 ProjectOnPlane(const Vector3& v, const Vector3& planeNormal) noexcept
{
	return v - Project(v, planeNormal);
}

inline void OrthoNormalize(Vector3& normal, Vector3& tangent) noexcept
{
	normal.Normalize();
	tangent = ProjectOnPlane(tangent, normal);
	tangent.Normalize();
}

inline void OrthoNormalize(Vector3& normal, Vector3& tangent, Vector3& binormal) noexcept
{
	OrthoNormalize(normal, tangent);
	binormal = Cross(normal, tangent);
	binormal.Normalize();
}

inline constexpr Vector3 Min(const Vector3& a, const Vector3& b) noexcept
{
	return Vector3{ agmath::Min(a.x, b.x), agmath::Min(a.y, b.y), agmath::Min(a.z, b.z) };
}

inline constexpr Vector3 Max(const Vector3& a, const Vector3& b) noexcept
{
	return Vector3{ agmath::Max(a.x, b.x), agmath::Max(a.y, b.y), agmath::Max(a.z, b.z) };
}

inline constexpr Vector3 Clamp(const Vector3& v, const Vector3& min, const Vector3& max) noexcept
{
	return Vector3{ agmath::Clamp(v.x, min.x, max.x), agmath::Clamp(v.y, min.y, max.y), agmath::Clamp(v.z, min.z, max.z) };
}

inline Vector3 ClampLength(const Vector3& v, float maxLength) noexcept
{
	float lenSq = v.LengthSquared();

	if (lenSq <= maxLength * maxLength)
	{
		return v;
	}

	return v * (maxLength * agmath::InvSqrt(lenSq));
}

inline float Angle(const Vector3& a, const Vector3& b) noexcept
{
	float lenSqA = a.LengthSquared();
	float lenSqB = b.LengthSquared();

	if (lenSqA <= agmath::EpsilonSquared || lenSqB <= agmath::EpsilonSquared)
	{
		return 0.0f;
	}

	Vector3 na = a * agmath::InvSqrt(lenSqA);
	Vector3 nb = b * agmath::InvSqrt(lenSqB);

	return agmath::Atan2(Cross(na, nb).Length(), Dot(na, nb)) * agmath::Rad2Deg;
}

inline float SignedAngle(const Vector3& a, const Vector3& b, const Vector3& axis) noexcept
{
	float lenSqA = a.LengthSquared();
	float lenSqB = b.LengthSquared();

	if (lenSqA <= agmath::EpsilonSquared || lenSqB <= agmath::EpsilonSquared)
	{
		return 0.0f;
	}

	Vector3 na = a * agmath::InvSqrt(lenSqA);
	Vector3 nb = b * agmath::InvSqrt(lenSqB);

	Vector3 cross = Cross(na, nb);
	float dot = Dot(na, nb);

	if (cross == Vector3::Zero && dot < 0.0f)
	{
		return 180.0f;
	}

	float angle = agmath::Atan2(cross.Length(), dot) * agmath::Rad2Deg;
	float sign = agmath::Sign(Dot(axis, cross));

	return angle * sign;
}

inline constexpr Vector3 Lerp(const Vector3& a, const Vector3& b, float t) noexcept
{
	return Vector3{ agmath::Lerp(a.x, b.x, t), agmath::Lerp(a.y, b.y, t), agmath::Lerp(a.z, b.z, t) };
}

inline constexpr Vector3 LerpUnclamped(const Vector3& a, const Vector3& b, float t) noexcept
{
	return Vector3{ agmath::LerpUnclamped(a.x, b.x, t), agmath::LerpUnclamped(a.y, b.y, t), agmath::LerpUnclamped(a.z, b.z, t) };
}

inline Vector3 MoveTowards(const Vector3& current, const Vector3& target, float maxDelta) noexcept
{
	Vector3 delta = target - current;
	float dist = delta.Length();

	if (dist == 0.0f || dist <= maxDelta)
	{
		return target;
	}

	return current + delta * (maxDelta / dist);
}

} // namespace agmath
