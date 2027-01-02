#pragma once

#include <stdexcept>

#include "agmath/constants.h"
#include "agmath/utilities.h"
#include "agmath/vector3.h"

namespace agmath
{

struct Quaternion
{
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float w = 0.0f;

	static const Quaternion Identity;

	const float& operator[](int index) const
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		case 2: return z;
		case 3: return w;
		default: throw std::out_of_range("Invalid Quaternion index!");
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
		default: throw std::out_of_range("Invalid Quaternion index!");
		}
	}

	constexpr Quaternion operator-() const noexcept
	{
		return Quaternion{ -x, -y, -z, -w };
	}

	constexpr Quaternion operator*(float scalar) const noexcept
	{
		return Quaternion{ x * scalar, y * scalar, z * scalar, w * scalar };
	}

	constexpr Quaternion operator/(float scalar) const noexcept
	{
		return Quaternion{ x / scalar, y / scalar, z / scalar, w / scalar };
	}

	constexpr Quaternion operator+(const Quaternion& other) const noexcept
	{
		return Quaternion{
			x + other.x,
			y + other.y,
			z + other.z,
			w + other.w
		};
	}

	constexpr Quaternion operator-(const Quaternion& other) const noexcept
	{
		return Quaternion{
			x - other.x,
			y - other.y,
			z - other.z,
			w - other.w
		};
	}

	constexpr Quaternion operator*(const Quaternion& other) const noexcept
	{
		return Quaternion{
			w * other.x + x * other.w + y * other.z - z * other.y,
			w * other.y - x * other.z + y * other.w + z * other.x,
			w * other.z + x * other.y - y * other.x + z * other.w,
			w * other.w - x * other.x - y * other.y - z * other.z
		};
	}

	constexpr Vector3 operator*(const Vector3& v) const noexcept
	{
		Vector3 qv{ x, y, z };
		Vector3 t = agmath::Cross(qv, v) * 2.0f;
		return v + t * w + agmath::Cross(qv, t);
	}

	constexpr Quaternion& operator*=(float scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		w *= scalar;
		return *this;
	}

	constexpr Quaternion& operator/=(float scalar) noexcept
	{
		x /= scalar;
		y /= scalar;
		z /= scalar;
		w /= scalar;
		return *this;
	}

	constexpr Quaternion& operator+=(const Quaternion& other) noexcept
	{
		x += other.x;
		y += other.y;
		z += other.z;
		w += other.w;
		return *this;
	}

	constexpr Quaternion& operator-=(const Quaternion& other) noexcept
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		w -= other.w;
		return *this;
	}

	constexpr Quaternion& operator*=(const Quaternion& other) noexcept
	{
		*this = *this * other;
		return *this;
	}

	constexpr bool operator==(const Quaternion& other) const noexcept
	{
		return x == other.x && y == other.y && z == other.z && w == other.w;
	}

	constexpr bool operator!=(const Quaternion& other) const noexcept
	{
		return !(*this == other);
	}

	friend constexpr Quaternion operator*(float scalar, const Quaternion& q) noexcept
	{
		return q * scalar;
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

	Quaternion GetNormalized() const noexcept
	{
		float lenSq = LengthSquared();

		if (lenSq <= agmath::EpsilonSquared)
		{
			return Identity;
		}

		return *this * agmath::InvSqrt(lenSq);
	}

	constexpr bool IsNormalized() const noexcept
	{
		return agmath::IsNearlyEqual(LengthSquared(), 1.0f, agmath::Epsilon);
	}

	Vector3 ToEulerAngles() const noexcept
	{
		Vector3 euler;
		float sinX = 2.0f * (w * x - y * z);

		if (sinX >= 1.0f - agmath::Epsilon)
		{
			euler.x = agmath::HalfPI;
		}
		else if (sinX <= -1.0f + agmath::Epsilon)
		{
			euler.x = -agmath::HalfPI;
		}
		else
		{
			euler.x = agmath::Asin(sinX);
		}

		if (agmath::Abs(sinX) < 1.0f - agmath::Epsilon)
		{
			euler.y = agmath::Atan2(2.0f * (w * y + x * z), 1.0f - 2.0f * (x * x + y * y));
			euler.z = agmath::Atan2(2.0f * (w * z + x * y), 1.0f - 2.0f * (x * x + z * z));
		}
		else
		{
			euler.y = 2.0f * agmath::Atan2(y, w);
			euler.z = 0.0f;
		}

		euler *= agmath::Rad2Deg;
		euler.x = agmath::WrapAngle(euler.x);
		euler.y = agmath::WrapAngle(euler.y);
		euler.z = agmath::WrapAngle(euler.z);

		return euler;
	}

	void ToAngleAxis(float& outAngle, Vector3& outAxis) const noexcept
	{
		float clampedW = agmath::Clamp(w, -1.0f, 1.0f);
		outAngle = 2.0f * agmath::Acos(clampedW) * agmath::Rad2Deg;
		outAxis = GetRotationAxis();
	}

	Vector3 GetRotationAxis() const noexcept
	{
		float sinSqHalfAngle = x * x + y * y + z * z;

		if (sinSqHalfAngle <= agmath::EpsilonSquared)
		{
			return Vector3::Right;
		}

		float invSinHalfAngle = agmath::InvSqrt(sinSqHalfAngle);

		return Vector3{ x * invSinHalfAngle, y * invSinHalfAngle, z * invSinHalfAngle };
	}

	constexpr Vector3 GetAxisX() const noexcept
	{
		return *this * Vector3::Right;
	}

	constexpr Vector3 GetAxisY() const noexcept
	{
		return *this * Vector3::Up;
	}

	constexpr Vector3 GetAxisZ() const noexcept
	{
		return *this * Vector3::Forward;
	}

	constexpr void Set(float newX, float newY, float newZ, float newW) noexcept
	{
		x = newX;
		y = newY;
		z = newZ;
		w = newW;
	}

	constexpr bool IsSameRotation(const Quaternion& other) const noexcept
	{
		float dot = agmath::Abs(x * other.x + y * other.y + z * other.z + w * other.w);
		return dot > 1.0f - agmath::Epsilon;
	}

	constexpr bool IsNearlyEqual(const Quaternion& other) const noexcept
	{
		float dx = x - other.x;
		float dy = y - other.y;
		float dz = z - other.z;
		float dw = w - other.w;
		return dx * dx + dy * dy + dz * dz + dw * dw <= agmath::EpsilonSquared;
	}
};

inline constexpr Quaternion Quaternion::Identity{ 0.0f, 0.0f, 0.0f, 1.0f };

inline constexpr float Dot(const Quaternion& a, const Quaternion& b) noexcept
{
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

inline float Angle(const Quaternion& a, const Quaternion& b) noexcept
{
	float dot = agmath::Clamp(agmath::Abs(Dot(a, b)), 0.0f, 1.0f);

	if (dot > 1.0f - agmath::Epsilon)
	{
		return 0.0f;
	}

	return 2.0f * agmath::Acos(dot) * agmath::Rad2Deg;
}

inline Quaternion AngleAxis(float angle, const Vector3& axis) noexcept
{
	float axisLenSq = axis.LengthSquared();

	if (axisLenSq <= agmath::EpsilonSquared)
	{
		return Quaternion::Identity;
	}

	Vector3 normalizedAxis = axis * agmath::InvSqrt(axisLenSq);

	float halfAngle = angle * agmath::PI / 360.0f;
	float sinHalf = agmath::Sin(halfAngle);
	float cosHalf = agmath::Cos(halfAngle);

	return Quaternion{
		normalizedAxis.x * sinHalf,
		normalizedAxis.y * sinHalf,
		normalizedAxis.z * sinHalf,
		cosHalf
	};
}

inline Quaternion Euler(float x, float y, float z) noexcept
{
	float halfX = x * agmath::PI / 360.0f;
	float halfY = y * agmath::PI / 360.0f;
	float halfZ = z * agmath::PI / 360.0f;

	Quaternion qx{ agmath::Sin(halfX), 0.0f, 0.0f, agmath::Cos(halfX) };
	Quaternion qy{ 0.0f, agmath::Sin(halfY), 0.0f, agmath::Cos(halfY) };
	Quaternion qz{ 0.0f, 0.0f, agmath::Sin(halfZ), agmath::Cos(halfZ) };

	return qy * qx * qz;
}

inline Quaternion FromToRotation(const Vector3& fromDirection, const Vector3& toDirection) noexcept
{
	float fromLenSq = fromDirection.LengthSquared();
	float toLenSq = toDirection.LengthSquared();

	if (fromLenSq <= agmath::EpsilonSquared || toLenSq <= agmath::EpsilonSquared)
	{
		return Quaternion::Identity;
	}

	Vector3 from = fromDirection * agmath::InvSqrt(fromLenSq);
	Vector3 to = toDirection * agmath::InvSqrt(toLenSq);
	float dot = agmath::Clamp(Dot(from, to), -1.0f, 1.0f);

	if (dot < -1.0f + agmath::Epsilon)
	{
		Vector3 basis;

		if (agmath::Abs(from.x) <= agmath::Abs(from.y) &&
			agmath::Abs(from.x) <= agmath::Abs(from.z))
		{
			basis = Vector3::Right;
		}
		else if (agmath::Abs(from.y) <= agmath::Abs(from.z))
		{
			basis = Vector3::Up;
		}
		else
		{
			basis = Vector3::Forward;
		}

		Vector3 axis = agmath::Cross(from, basis).GetNormalized();

		return Quaternion{ axis.x, axis.y, axis.z, 0.0f };
	}

	Vector3 cross = agmath::Cross(from, to);
	Quaternion result{ cross.x, cross.y, cross.z, 1.0f + dot };

	return result.GetNormalized();
}

inline Quaternion LookRotation(const Vector3& forward, const Vector3& upwards) noexcept
{
	float forwardLenSq = forward.LengthSquared();

	if (forwardLenSq <= agmath::EpsilonSquared)
	{
		return Quaternion::Identity;
	}

	Vector3 f = forward * agmath::InvSqrt(forwardLenSq);
	Vector3 right = agmath::Cross(upwards, f);

	if (right.LengthSquared() <= agmath::EpsilonSquared)
	{
		return FromToRotation(Vector3::Forward, f);
	}

	right.Normalize();

	Vector3 up = agmath::Cross(f, right);

	float m00 = right.x;
	float m01 = up.x;
	float m02 = f.x;

	float m10 = right.y;
	float m11 = up.y;
	float m12 = f.y;

	float m20 = right.z;
	float m21 = up.z;
	float m22 = f.z;

	float trace = m00 + m11 + m22;
	Quaternion result;

	if (trace > 0.0f)
	{
		float s = agmath::Sqrt(trace + 1.0f) * 2.0f;

		result.w = 0.25f * s;
		result.x = (m21 - m12) / s;
		result.y = (m02 - m20) / s;
		result.z = (m10 - m01) / s;
	}
	else if (m00 > m11 && m00 > m22)
	{
		float s = agmath::Sqrt(1.0f + m00 - m11 - m22) * 2.0f;

		result.w = (m21 - m12) / s;
		result.x = 0.25f * s;
		result.y = (m01 + m10) / s;
		result.z = (m02 + m20) / s;
	}
	else if (m11 > m22)
	{
		float s = agmath::Sqrt(1.0f + m11 - m00 - m22) * 2.0f;

		result.w = (m02 - m20) / s;
		result.x = (m01 + m10) / s;
		result.y = 0.25f * s;
		result.z = (m12 + m21) / s;
	}
	else
	{
		float s = agmath::Sqrt(1.0f + m22 - m00 - m11) * 2.0f;

		result.w = (m10 - m01) / s;
		result.x = (m02 + m20) / s;
		result.y = (m12 + m21) / s;
		result.z = 0.25f * s;
	}

	return result.GetNormalized();
}

inline constexpr Quaternion Inverse(const Quaternion& rotation) noexcept
{
	float lenSq = rotation.LengthSquared();

	if (lenSq <= agmath::EpsilonSquared)
	{
		return Quaternion::Identity;
	}

	return Quaternion{ -rotation.x, -rotation.y, -rotation.z, rotation.w } / lenSq;
}

inline Quaternion LerpUnclamped(const Quaternion& a, const Quaternion& b, float t) noexcept
{
	Quaternion end = b;

	if (Dot(a, end) < 0.0f)
	{
		end = -end;
	}

	return (a + (end - a) * t).GetNormalized();
}

inline Quaternion Lerp(const Quaternion& a, const Quaternion& b, float t) noexcept
{
	return LerpUnclamped(a, b, agmath::Clamp01(t));
}

inline Quaternion SlerpUnclamped(const Quaternion& a, const Quaternion& b, float t) noexcept
{
	Quaternion end = b;
	float dot = Dot(a, end);

	if (dot < 0.0f)
	{
		end = -end;
		dot = -dot;
	}

	dot = agmath::Clamp(dot, -1.0f, 1.0f);

	if (dot > 0.9995f)
	{
		return (a + (end - a) * t).GetNormalized();
	}

	float theta = agmath::Acos(dot);
	float sinTheta = agmath::Sin(theta);

	float weightA = agmath::Sin((1.0f - t) * theta) / sinTheta;
	float weightB = agmath::Sin(t * theta) / sinTheta;

	return (a * weightA + end * weightB).GetNormalized();
}

inline Quaternion Slerp(const Quaternion& a, const Quaternion& b, float t) noexcept
{
	return SlerpUnclamped(a, b, agmath::Clamp01(t));
}

inline Quaternion RotateTowards(const Quaternion& from, const Quaternion& to, float maxDegreesDelta) noexcept
{
	float angle = Angle(from, to);

	if (angle == 0.0f)
	{
		return to;
	}

	float t = agmath::Min(1.0f, maxDegreesDelta / angle);

	return SlerpUnclamped(from, to, t);
}

} // namespace agmath
