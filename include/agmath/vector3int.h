#pragma once

#include <stdexcept>

#include "agmath/constants.h"
#include "agmath/utilities.h"

namespace agmath
{

struct Vector3Int
{
	int x = 0;
	int y = 0;
	int z = 0;

	static const Vector3Int Zero;
	static const Vector3Int One;
	static const Vector3Int Up;
	static const Vector3Int Down;
	static const Vector3Int Left;
	static const Vector3Int Right;
	static const Vector3Int Forward;
	static const Vector3Int Back;

	const int& operator[](int index) const
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		case 2: return z;
		default: throw std::out_of_range("Invalid Vector3Int index!");
		}
	}

	int& operator[](int index)
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		case 2: return z;
		default: throw std::out_of_range("Invalid Vector3Int index!");
		}
	}

	constexpr Vector3Int operator-() const noexcept
	{
		return Vector3Int{ -x, -y, -z };
	}

	constexpr Vector3Int operator*(int scalar) const noexcept
	{
		return Vector3Int{ x * scalar, y * scalar, z * scalar };
	}

	constexpr Vector3Int operator/(int scalar) const noexcept
	{
		return Vector3Int{ x / scalar, y / scalar, z / scalar };
	}

	constexpr Vector3Int operator+(const Vector3Int& other) const noexcept
	{
		return Vector3Int{ x + other.x, y + other.y, z + other.z };
	}

	constexpr Vector3Int operator-(const Vector3Int& other) const noexcept
	{
		return Vector3Int{ x - other.x, y - other.y, z - other.z };
	}

	constexpr Vector3Int operator*(const Vector3Int& other) const noexcept
	{
		return Vector3Int{ x * other.x, y * other.y, z * other.z };
	}

	constexpr Vector3Int operator/(const Vector3Int& other) const noexcept
	{
		return Vector3Int{ x / other.x, y / other.y, z / other.z };
	}

	constexpr Vector3Int& operator*=(int scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		return *this;
	}

	constexpr Vector3Int& operator/=(int scalar) noexcept
	{
		x /= scalar;
		y /= scalar;
		z /= scalar;
		return *this;
	}

	constexpr Vector3Int& operator+=(const Vector3Int& other) noexcept
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}

	constexpr Vector3Int& operator-=(const Vector3Int& other) noexcept
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}

	constexpr Vector3Int& operator*=(const Vector3Int& other) noexcept
	{
		x *= other.x;
		y *= other.y;
		z *= other.z;
		return *this;
	}

	constexpr Vector3Int& operator/=(const Vector3Int& other) noexcept
	{
		x /= other.x;
		y /= other.y;
		z /= other.z;
		return *this;
	}

	constexpr bool operator==(const Vector3Int& other) const noexcept
	{
		return x == other.x && y == other.y && z == other.z;
	}

	constexpr bool operator!=(const Vector3Int& other) const noexcept
	{
		return !(*this == other);
	}

	friend constexpr Vector3Int operator*(int scalar, const Vector3Int& v) noexcept
	{
		return v * scalar;
	}

	float Length() const noexcept
	{
		float fx = static_cast<float>(x);
		float fy = static_cast<float>(y);
		float fz = static_cast<float>(z);
		return agmath::Sqrt(fx * fx + fy * fy + fz * fz);
	}

	constexpr int LengthSquared() const noexcept
	{
		return x * x + y * y + z * z;
	}

	constexpr Vector3Int GetAbs() const noexcept
	{
		return Vector3Int{ agmath::Abs(x), agmath::Abs(y), agmath::Abs(z) };
	}

	constexpr int GetMin() const noexcept
	{
		return agmath::Min3(x, y, z);
	}

	constexpr int GetMax() const noexcept
	{
		return agmath::Max3(x, y, z);
	}

	constexpr void Set(int newX, int newY, int newZ) noexcept
	{
		x = newX;
		y = newY;
		z = newZ;
	}
};

inline constexpr Vector3Int Vector3Int::Zero{ 0, 0, 0 };
inline constexpr Vector3Int Vector3Int::One{ 1, 1, 1 };
inline constexpr Vector3Int Vector3Int::Up{ 0, 1, 0 };
inline constexpr Vector3Int Vector3Int::Down{ 0, -1, 0 };
inline constexpr Vector3Int Vector3Int::Left{ -1, 0, 0 };
inline constexpr Vector3Int Vector3Int::Right{ 1, 0, 0 };
inline constexpr Vector3Int Vector3Int::Forward{ 0, 0, 1 };
inline constexpr Vector3Int Vector3Int::Back{ 0, 0, -1 };

inline constexpr int Dot(const Vector3Int& a, const Vector3Int& b) noexcept
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr Vector3Int Cross(const Vector3Int& a, const Vector3Int& b) noexcept
{
	return Vector3Int{ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
}

inline float Distance(const Vector3Int& a, const Vector3Int& b) noexcept
{
	double dx = static_cast<double>(a.x) - b.x;
	double dy = static_cast<double>(a.y) - b.y;
	double dz = static_cast<double>(a.z) - b.z;
	return static_cast<float>(agmath::Sqrt(dx * dx + dy * dy + dz * dz));
}

inline constexpr int DistanceSquared(const Vector3Int& a, const Vector3Int& b) noexcept
{
	return (a - b).LengthSquared();
}

inline constexpr Vector3Int Min(const Vector3Int& a, const Vector3Int& b) noexcept
{
	return Vector3Int{ agmath::Min(a.x, b.x), agmath::Min(a.y, b.y), agmath::Min(a.z, b.z) };
}

inline constexpr Vector3Int Max(const Vector3Int& a, const Vector3Int& b) noexcept
{
	return Vector3Int{ agmath::Max(a.x, b.x), agmath::Max(a.y, b.y), agmath::Max(a.z, b.z) };
}

inline constexpr Vector3Int Clamp(const Vector3Int& v, const Vector3Int& min, const Vector3Int& max) noexcept
{
	return Vector3Int{ agmath::Clamp(v.x, min.x, max.x), agmath::Clamp(v.y, min.y, max.y), agmath::Clamp(v.z, min.z, max.z) };
}

} // namespace agmath
