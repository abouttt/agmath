#pragma once

#include <cmath>

#include "agmath/constants.h"

namespace agmath
{

template <typename T>
inline constexpr T Abs(T x) noexcept
{
	return (x == T(0)) ? T(0) : ((x < T(0)) ? -x : x);
}

template <typename T>
inline constexpr T Min(T a, T b) noexcept
{
	return (b < a) ? b : a;
}

template <typename T>
inline constexpr T Min3(T a, T b, T c) noexcept
{
	return Min(Min(a, b), c);
}

template <typename T>
inline constexpr T Max(T a, T b) noexcept
{
	return (a < b) ? b : a;
}

template <typename T>
inline constexpr T Max3(T a, T b, T c) noexcept
{
	return Max(Max(a, b), c);
}

template <typename T>
inline constexpr T Sign(T x) noexcept
{
	return (x > T(0)) ? T(1) : ((x < T(0)) ? T(-1) : T(0));
}

template <typename T>
inline constexpr T Clamp(T x, T min, T max) noexcept
{
	return (x < min) ? min : (x > max) ? max : x;
}

inline constexpr float Clamp01(float x) noexcept
{
	return (x < 0.0f) ? 0.0f : (x > 1.0f) ? 1.0f : x;
}

template <typename T>
inline constexpr T Square(T x) noexcept
{
	return x * x;
}

template <typename T>
inline constexpr T Cube(T x) noexcept
{
	return x * x * x;
}

template <typename T>
inline constexpr bool IsInRange(T x, T min, T max) noexcept
{
	return (x >= min) && (x < max);
}

inline constexpr bool IsNearlyEqual(float a, float b, float tolerance = agmath::Epsilon) noexcept
{
	return (a == b) || (Abs(a - b) <= tolerance);
}

inline constexpr bool IsNearlyZero(float x, float tolerance = agmath::Epsilon) noexcept
{
	return Abs(x) <= tolerance;
}

inline constexpr int Mod(int a, int m) noexcept
{
	int r = a % m;
	return (r < 0) ? r + m : r;
}

inline float Mod(float a, float m) noexcept
{
	float r = std::fmod(a, m);

	if (r < 0.0f)
	{
		r += m;
	}

	return (r >= m || r == 0.0f) ? 0.0f : r;
}

inline float Frac(float x) noexcept
{
	return Mod(x, 1.0f);
}

inline float PingPong(float t, float length) noexcept
{
	return length - Abs(Mod(t, length * 2.0f) - length);
}

inline float WrapAngle(float angle) noexcept
{
	return Mod(angle + 180.0f, 360.0f) - 180.0f;
}

inline float DeltaAngle(float current, float target) noexcept
{
	return WrapAngle(target - current);
}

inline float ClampAngle(float angle, float min, float max) noexcept
{
	return Clamp(WrapAngle(angle), min, max);
}

inline constexpr float Lerp(float a, float b, float t) noexcept
{
	return a + (b - a) * Clamp01(t);
}

inline constexpr float LerpUnclamped(float a, float b, float t) noexcept
{
	return a + (b - a) * t;
}

inline float LerpAngle(float a, float b, float t) noexcept
{
	float delta = DeltaAngle(a, b);
	return a + delta * Clamp01(t);
}

inline constexpr float InverseLerp(float a, float b, float value) noexcept
{
	return (a != b) ? Clamp01((value - a) / (b - a)) : 0.0f;
}

inline constexpr float Remap(float value, float oldMin, float oldMax, float newMin, float newMax) noexcept
{
	float t = (oldMax != oldMin) ? (value - oldMin) / (oldMax - oldMin) : 0.0f;
	return Lerp(newMin, newMax, t);
}

inline constexpr float RemapUnclamped(float value, float oldMin, float oldMax, float newMin, float newMax) noexcept
{
	float t = (oldMax != oldMin) ? (value - oldMin) / (oldMax - oldMin) : 0.0f;
	return LerpUnclamped(newMin, newMax, t);
}

inline constexpr float MoveTowards(float current, float target, float maxDelta) noexcept
{
	float delta = target - current;

	if (Abs(delta) <= maxDelta)
	{
		return target;
	}

	return current + Sign(delta) * maxDelta;
}

inline float MoveTowardsAngle(float current, float target, float maxDelta) noexcept
{
	float delta = DeltaAngle(current, target);
	return MoveTowards(current, current + delta, maxDelta);
}

inline constexpr float SmoothStep(float from, float to, float t) noexcept
{
	t = Clamp01(t);
	t = t * t * (3.0f - 2.0f * t);
	return from + (to - from) * t;
}

inline constexpr int NextPowerOfTwo(int x) noexcept
{
	if (x <= 1)
	{
		return 1;
	}

	x--;
	x |= x >> 1;
	x |= x >> 2;
	x |= x >> 4;
	x |= x >> 8;
	x |= x >> 16;
	x++;

	return x;
}

inline constexpr int ClosestPowerOfTwo(int x) noexcept
{
	if (x <= 1)
	{
		return 1;
	}

	int next = NextPowerOfTwo(x);
	int prev = next >> 1;

	if (x - prev < next - x)
	{
		return prev;
	}

	return next;
}

inline constexpr bool IsPowerOfTwo(int x) noexcept
{
	return (x > 0) && (x & (x - 1)) == 0;
}

inline constexpr bool IsEven(int x) noexcept
{
	return (x & 1) == 0;
}

inline constexpr bool IsOdd(int x) noexcept
{
	return (x & 1) != 0;
}

inline float Floor(float x) noexcept
{
	return std::floor(x);
}

inline float Ceil(float x) noexcept
{
	return std::ceil(x);
}

inline float Round(float x) noexcept
{
	return std::round(x);
}

inline int FloorToInt(float x) noexcept
{
	return static_cast<int>(std::floor(x));
}

inline int CeilToInt(float x) noexcept
{
	return static_cast<int>(std::ceil(x));
}

inline int RoundToInt(float x) noexcept
{
	return static_cast<int>(std::round(x));
}

inline float Snap(float x, float step) noexcept
{
	return Round(x / step) * step;
}

inline float Pow(float x, float y) noexcept
{
	return std::pow(x, y);
}

inline float Sqrt(float x) noexcept
{
	return std::sqrt(x);
}

inline float InvSqrt(float x) noexcept
{
	return 1.0f / std::sqrt(x);
}

inline float Sin(float x) noexcept
{
	return std::sin(x);
}

inline float Cos(float x) noexcept
{
	return std::cos(x);
}

inline float Tan(float x) noexcept
{
	return std::tan(x);
}

inline float Asin(float x) noexcept
{
	return std::asin(x);
}

inline float Acos(float x) noexcept
{
	return std::acos(x);
}

inline float Atan(float x) noexcept
{
	return std::atan(x);
}

inline float Atan2(float y, float x) noexcept
{
	return std::atan2(y, x);
}

inline float Exp(float x) noexcept
{
	return std::exp(x);
}

inline float Log(float x) noexcept
{
	return std::log(x);
}

inline float Log(float x, float base) noexcept
{
	return std::log(x) / std::log(base);
}

inline float Log2(float x) noexcept
{
	return std::log2(x);
}

inline float Log10(float x) noexcept
{
	return std::log10(x);
}

} // namespace agmath
