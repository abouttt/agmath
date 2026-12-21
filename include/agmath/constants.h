#pragma once

#include <limits>
#include <numbers>

namespace agmath
{

inline constexpr float Epsilon = 1e-6f;
inline constexpr float EpsilonSqLength = Epsilon * Epsilon;
inline constexpr float Infinity = std::numeric_limits<float>::infinity();
inline constexpr float NaN = std::numeric_limits<float>::quiet_NaN();

inline constexpr float PI = std::numbers::pi_v<float>;
inline constexpr float TwoPI = 2.0f * PI;
inline constexpr float HalfPI = 0.5f * PI;
inline constexpr float InvPI = std::numbers::inv_pi_v<float>;

inline constexpr float Deg2Rad = PI / 180.0f;
inline constexpr float Rad2Deg = 180.0f / PI;

} // namespace agmath
