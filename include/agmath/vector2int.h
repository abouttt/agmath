#pragma once

#include <stdexcept>

#include "agmath/constants.h"
#include "agmath/utilities.h"

namespace agmath
{

struct Vector2Int
{
	int x = 0;
	int y = 0;

	static const Vector2Int Zero;
	static const Vector2Int One;
	static const Vector2Int Up;
	static const Vector2Int Down;
	static const Vector2Int Left;
	static const Vector2Int Right;

	const int& operator[](int index) const
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		default: throw std::out_of_range("Invalid Vector2Int index!");
		}
	}

	int& operator[](int index)
	{
		switch (index)
		{
		case 0: return x;
		case 1: return y;
		default: throw std::out_of_range("Invalid Vector2Int index!");
		}
	}

	constexpr Vector2Int operator-() const noexcept
	{
		return Vector2Int{ -x, -y };
	}

	constexpr Vector2Int operator*(int scalar) const noexcept
	{
		return Vector2Int{ x * scalar, y * scalar };
	}

	constexpr Vector2Int operator/(int scalar) const noexcept
	{
		return Vector2Int{ x / scalar, y / scalar };
	}

	constexpr Vector2Int operator+(const Vector2Int& other) const noexcept
	{
		return Vector2Int{ x + other.x, y + other.y };
	}

	constexpr Vector2Int operator-(const Vector2Int& other) const noexcept
	{
		return Vector2Int{ x - other.x, y - other.y };
	}

	constexpr Vector2Int operator*(const Vector2Int& other) const noexcept
	{
		return Vector2Int{ x * other.x, y * other.y };
	}

	constexpr Vector2Int operator/(const Vector2Int& other) const noexcept
	{
		return Vector2Int{ x / other.x, y / other.y };
	}

	constexpr Vector2Int& operator*=(int scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		return *this;
	}

	constexpr Vector2Int& operator/=(int scalar) noexcept
	{
		x /= scalar;
		y /= scalar;
		return *this;
	}

	constexpr Vector2Int& operator+=(const Vector2Int& other) noexcept
	{
		x += other.x;
		y += other.y;
		return *this;
	}

	constexpr Vector2Int& operator-=(const Vector2Int& other) noexcept
	{
		x -= other.x;
		y -= other.y;
		return *this;
	}

	constexpr Vector2Int& operator*=(const Vector2Int& other) noexcept
	{
		x *= other.x;
		y *= other.y;
		return *this;
	}

	constexpr Vector2Int& operator/=(const Vector2Int& other) noexcept
	{
		x /= other.x;
		y /= other.y;
		return *this;
	}

	constexpr bool operator==(const Vector2Int& other) const noexcept
	{
		return x == other.x && y == other.y;
	}

	constexpr bool operator!=(const Vector2Int& other) const noexcept
	{
		return !(*this == other);
	}

	friend constexpr Vector2Int operator*(int scalar, const Vector2Int& v) noexcept
	{
		return v * scalar;
	}

	float Length() const noexcept
	{
		float fx = static_cast<float>(x);
		float fy = static_cast<float>(y);
		return agmath::Sqrt(fx * fx + fy * fy);
	}

	constexpr int LengthSquared() const noexcept
	{
		return x * x + y * y;
	}

	constexpr Vector2Int GetAbs() const noexcept
	{
		return Vector2Int{ agmath::Abs(x), agmath::Abs(y) };
	}

	constexpr int GetMin() const noexcept
	{
		return agmath::Min(x, y);
	}

	constexpr int GetMax() const noexcept
	{
		return agmath::Max(x, y);
	}

	constexpr void Set(int newX, int newY) noexcept
	{
		x = newX;
		y = newY;
	}
};

inline constexpr Vector2Int Vector2Int::Zero{ 0, 0 };
inline constexpr Vector2Int Vector2Int::One{ 1, 1 };
inline constexpr Vector2Int Vector2Int::Up{ 0, 1 };
inline constexpr Vector2Int Vector2Int::Down{ 0, -1 };
inline constexpr Vector2Int Vector2Int::Left{ -1, 0 };
inline constexpr Vector2Int Vector2Int::Right{ 1, 0 };

inline constexpr int Dot(const Vector2Int& a, const Vector2Int& b) noexcept
{
	return a.x * b.x + a.y * b.y;
}

inline constexpr int Cross(const Vector2Int& a, const Vector2Int& b) noexcept
{
	return a.x * b.y - a.y * b.x;
}

inline float Distance(const Vector2Int& a, const Vector2Int& b) noexcept
{
	double dx = static_cast<double>(a.x) - b.x;
	double dy = static_cast<double>(a.y) - b.y;
	return static_cast<float>(agmath::Sqrt(dx * dx + dy * dy));
}

inline constexpr int DistanceSquared(const Vector2Int& a, const Vector2Int& b) noexcept
{
	return (a - b).LengthSquared();
}

inline constexpr Vector2Int Perpendicular(const Vector2Int& v) noexcept
{
	return Vector2Int{ -v.y, v.x };
}

inline constexpr Vector2Int Min(const Vector2Int& a, const Vector2Int& b) noexcept
{
	return Vector2Int{ agmath::Min(a.x, b.x), agmath::Min(a.y, b.y) };
}

inline constexpr Vector2Int Max(const Vector2Int& a, const Vector2Int& b) noexcept
{
	return Vector2Int{ agmath::Max(a.x, b.x), agmath::Max(a.y, b.y) };
}

inline constexpr Vector2Int Clamp(const Vector2Int& v, const Vector2Int& min, const Vector2Int& max) noexcept
{
	return Vector2Int{ agmath::Clamp(v.x, min.x, max.x), agmath::Clamp(v.y, min.y, max.y) };
}

} // namespace agmath
