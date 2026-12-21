#include <gtest/gtest.h>
#include <agmath/utilities.h>

TEST(Utilities, Arithmetic)
{
	EXPECT_EQ(agmath::Abs(-5.0f), 5.0f);
	EXPECT_EQ(agmath::Abs(5.0f), 5.0f);
	EXPECT_EQ(agmath::Abs(0.0f), 0.0f);
	EXPECT_FALSE(std::signbit(agmath::Abs(-0.0f)));
	EXPECT_EQ(agmath::Abs(-5), 5);

	EXPECT_EQ(agmath::Min(3.0f, 5.0f), 3.0f);
	EXPECT_EQ(agmath::Max(3.0f, 5.0f), 5.0f);
	EXPECT_EQ(agmath::Min3(3.0f, 1.0f, 2.0f), 1.0f);
	EXPECT_EQ(agmath::Max3(3.0f, 1.0f, 2.0f), 3.0f);

	EXPECT_EQ(agmath::Sign(5.0f), 1.0f);
	EXPECT_EQ(agmath::Sign(-5.0f), -1.0f);
	EXPECT_EQ(agmath::Sign(0.0f), 0.0f);
	EXPECT_EQ(agmath::Sign(-0.0f), 0.0f);
	EXPECT_EQ(agmath::Sign(-5), -1);

	EXPECT_EQ(agmath::Clamp(5.0f, 0.0f, 10.0f), 5.0f);
	EXPECT_EQ(agmath::Clamp(-5.0f, 0.0f, 10.0f), 0.0f);
	EXPECT_EQ(agmath::Clamp(15.0f, 0.0f, 10.0f), 10.0f);
	EXPECT_EQ(agmath::Clamp01(0.5f), 0.5f);
	EXPECT_EQ(agmath::Clamp01(-0.5f), 0.0f);
	EXPECT_EQ(agmath::Clamp01(1.5f), 1.0f);

	EXPECT_EQ(agmath::Square(3.0f), 9.0f);
	EXPECT_EQ(agmath::Cube(3.0f), 27.0f);
}

TEST(Utilities, Comparison)
{
	EXPECT_TRUE(agmath::IsInRange(5.0f, 0.0f, 10.0f));
	EXPECT_FALSE(agmath::IsInRange(10.0f, 0.0f, 10.0f));
	EXPECT_FALSE(agmath::IsInRange(-1.0f, 0.0f, 10.0f));
	EXPECT_FALSE(agmath::IsInRange(5.0f, 5.0f, 5.0f));

	EXPECT_TRUE(agmath::IsNearlyEqual(1.0f, 1.0f));
	EXPECT_TRUE(agmath::IsNearlyEqual(1.0f, 1.0f + agmath::Epsilon / 2.0f));
	EXPECT_FALSE(agmath::IsNearlyEqual(1.0f, 1.0f + agmath::Epsilon * 10.0f));
	EXPECT_TRUE(agmath::IsNearlyEqual(agmath::Infinity, agmath::Infinity));
	EXPECT_FALSE(agmath::IsNearlyEqual(agmath::NaN, agmath::NaN));

	EXPECT_TRUE(agmath::IsNearlyZero(0.0f));
	EXPECT_TRUE(agmath::IsNearlyZero(-0.0f));
	EXPECT_FALSE(agmath::IsNearlyZero(1.0f));
}

TEST(Utilities, Modulo)
{
	EXPECT_EQ(agmath::Mod(7, 3), 1);
	EXPECT_EQ(agmath::Mod(-7, 3), 2);
	EXPECT_EQ(agmath::Mod(0, 3), 0);
	EXPECT_EQ(agmath::Mod(6, 3), 0);

	EXPECT_EQ(agmath::Mod(5.5f, 3.0f), 2.5f);
	EXPECT_EQ(agmath::Mod(-1.0f, 3.0f), 2.0f);
	EXPECT_EQ(agmath::Mod(6.0f, 3.0f), 0.0f);
	EXPECT_FALSE(std::signbit(agmath::Mod(-4.0f, 2.0f)));

	EXPECT_EQ(agmath::Frac(2.75f), 0.75f);
	EXPECT_EQ(agmath::Frac(-0.25f), 0.75f);
	EXPECT_EQ(agmath::Frac(0.0f), 0.0f);
	EXPECT_EQ(agmath::Frac(1.0f), 0.0f);

	EXPECT_EQ(agmath::PingPong(0.0f, 10.0f), 0.0f);
	EXPECT_EQ(agmath::PingPong(5.0f, 10.0f), 5.0f);
	EXPECT_EQ(agmath::PingPong(10.0f, 10.0f), 10.0f);
	EXPECT_EQ(agmath::PingPong(15.0f, 10.0f), 5.0f);
	EXPECT_EQ(agmath::PingPong(20.0f, 10.0f), 0.0f);
	EXPECT_EQ(agmath::PingPong(-5.0f, 10.0f), 5.0f);
}

TEST(Utilities, Angle)
{
	EXPECT_EQ(agmath::WrapAngle(0.0f), 0.0f);
	EXPECT_EQ(agmath::WrapAngle(90.0f), 90.0f);
	EXPECT_EQ(agmath::WrapAngle(-90.0f), -90.0f);
	EXPECT_EQ(agmath::WrapAngle(180.0f), -180.0f);
	EXPECT_EQ(agmath::WrapAngle(-180.0f), -180.0f);
	EXPECT_EQ(agmath::WrapAngle(270.0f), -90.0f);
	EXPECT_EQ(agmath::WrapAngle(360.0f), 0.0f);

	EXPECT_EQ(agmath::DeltaAngle(0.0f, 90.0f), 90.0f);
	EXPECT_EQ(agmath::DeltaAngle(0.0f, -90.0f), -90.0f);
	EXPECT_EQ(agmath::DeltaAngle(0.0f, 180.0f), -180.0f);
	EXPECT_EQ(agmath::DeltaAngle(170.0f, -170.0f), 20.0f);
	EXPECT_EQ(agmath::DeltaAngle(350.0f, 10.0f), 20.0f);
	EXPECT_EQ(agmath::DeltaAngle(10.0f, 350.0f), -20.0f);

	EXPECT_EQ(agmath::ClampAngle(30.0f, -90.0f, 90.0f), 30.0f);
	EXPECT_EQ(agmath::ClampAngle(100.0f, -90.0f, 90.0f), 90.0f);
	EXPECT_EQ(agmath::ClampAngle(-100.0f, -90.0f, 90.0f), -90.0f);
	EXPECT_EQ(agmath::ClampAngle(200.0f, -90.0f, 90.0f), -90.0f);
}

TEST(Utilities, Interpolation)
{
	EXPECT_EQ(agmath::Lerp(0.0f, 10.0f, 0.5f), 5.0f);
	EXPECT_EQ(agmath::Lerp(0.0f, 10.0f, -0.5f), 0.0f);
	EXPECT_EQ(agmath::Lerp(0.0f, 10.0f, 1.5f), 10.0f);
	EXPECT_EQ(agmath::LerpUnclamped(0.0f, 10.0f, 2.0f), 20.0f);
	EXPECT_EQ(agmath::LerpUnclamped(0.0f, 10.0f, -1.0f), -10.0f);

	EXPECT_EQ(agmath::LerpAngle(0.0f, 90.0f, 0.5f), 45.0f);
	EXPECT_EQ(agmath::LerpAngle(170.0f, -170.0f, 0.5f), 180.0f);

	EXPECT_EQ(agmath::InverseLerp(0.0f, 10.0f, 5.0f), 0.5f);
	EXPECT_EQ(agmath::InverseLerp(0.0f, 10.0f, -5.0f), 0.0f);
	EXPECT_EQ(agmath::InverseLerp(0.0f, 10.0f, 15.0f), 1.0f);
	EXPECT_EQ(agmath::InverseLerp(5.0f, 5.0f, 5.0f), 0.0f);

	EXPECT_EQ(agmath::Remap(5.0f, 0.0f, 10.0f, 0.0f, 100.0f), 50.0f);
	EXPECT_EQ(agmath::Remap(-5.0f, 0.0f, 10.0f, 0.0f, 100.0f), 0.0f);
	EXPECT_EQ(agmath::Remap(15.0f, 0.0f, 10.0f, 0.0f, 100.0f), 100.0f);
}

TEST(Utilities, Movement)
{
	EXPECT_EQ(agmath::MoveTowards(0.0f, 10.0f, 3.0f), 3.0f);
	EXPECT_EQ(agmath::MoveTowards(0.0f, 10.0f, 15.0f), 10.0f);
	EXPECT_EQ(agmath::MoveTowards(10.0f, 0.0f, 3.0f), 7.0f);
	EXPECT_EQ(agmath::MoveTowards(5.0f, 5.0f, 3.0f), 5.0f);
	EXPECT_EQ(agmath::MoveTowards(0.0f, 10.0f, -5.0f), 0.0f);

	EXPECT_EQ(agmath::MoveTowardsAngle(0.0f, 90.0f, 30.0f), 30.0f);
	EXPECT_EQ(agmath::MoveTowardsAngle(0.0f, 90.0f, 100.0f), 90.0f);
	EXPECT_EQ(agmath::MoveTowardsAngle(170.0f, -170.0f, 10.0f), 180.0f);
}

TEST(Utilities, Smoothing)
{
	EXPECT_EQ(agmath::SmoothStep(0.0f, 10.0f, 0.0f), 0.0f);
	EXPECT_EQ(agmath::SmoothStep(0.0f, 10.0f, 1.0f), 10.0f);
	EXPECT_EQ(agmath::SmoothStep(0.0f, 10.0f, 0.5f), 5.0f);
	EXPECT_EQ(agmath::SmoothStep(0.0f, 10.0f, -0.5f), 0.0f);
	EXPECT_EQ(agmath::SmoothStep(0.0f, 10.0f, 1.5f), 10.0f);
}

TEST(Utilities, Integer)
{
	EXPECT_EQ(agmath::NextPowerOfTwo(0), 1);
	EXPECT_EQ(agmath::NextPowerOfTwo(1), 1);
	EXPECT_EQ(agmath::NextPowerOfTwo(2), 2);
	EXPECT_EQ(agmath::NextPowerOfTwo(3), 4);
	EXPECT_EQ(agmath::NextPowerOfTwo(5), 8);
	EXPECT_EQ(agmath::NextPowerOfTwo(8), 8);
	EXPECT_EQ(agmath::NextPowerOfTwo(9), 16);

	EXPECT_EQ(agmath::ClosestPowerOfTwo(0), 1);
	EXPECT_EQ(agmath::ClosestPowerOfTwo(3), 4);
	EXPECT_EQ(agmath::ClosestPowerOfTwo(5), 4);
	EXPECT_EQ(agmath::ClosestPowerOfTwo(7), 8);

	EXPECT_FALSE(agmath::IsPowerOfTwo(0));
	EXPECT_TRUE(agmath::IsPowerOfTwo(1));
	EXPECT_TRUE(agmath::IsPowerOfTwo(8));
	EXPECT_FALSE(agmath::IsPowerOfTwo(7));
	EXPECT_FALSE(agmath::IsPowerOfTwo(-1));

	EXPECT_TRUE(agmath::IsEven(0));
	EXPECT_TRUE(agmath::IsEven(-2));
	EXPECT_FALSE(agmath::IsEven(1));
	EXPECT_TRUE(agmath::IsOdd(1));
	EXPECT_TRUE(agmath::IsOdd(-1));
	EXPECT_FALSE(agmath::IsOdd(0));
}

TEST(Utilities, Rounding)
{
	EXPECT_EQ(agmath::Floor(2.7f), 2.0f);
	EXPECT_EQ(agmath::Floor(-2.3f), -3.0f);
	EXPECT_EQ(agmath::Ceil(2.3f), 3.0f);
	EXPECT_EQ(agmath::Ceil(-2.7f), -2.0f);
	EXPECT_EQ(agmath::Round(2.5f), 3.0f);
	EXPECT_EQ(agmath::Round(-2.5f), -3.0f);

	EXPECT_EQ(agmath::FloorToInt(2.7f), 2);
	EXPECT_EQ(agmath::FloorToInt(-2.3f), -3);
	EXPECT_EQ(agmath::CeilToInt(2.3f), 3);
	EXPECT_EQ(agmath::RoundToInt(2.5f), 3);

	EXPECT_EQ(agmath::Snap(7.3f, 0.5f), 7.5f);
	EXPECT_EQ(agmath::Snap(3.14f, 1.0f), 3.0f);
	EXPECT_EQ(agmath::Snap(7.6f, 0.5f), 7.5f);
}

TEST(Utilities, PowerRoot)
{
	EXPECT_FLOAT_EQ(agmath::Pow(2.0f, 3.0f), 8.0f);
	EXPECT_FLOAT_EQ(agmath::Pow(2.0f, 10.0f), 1024.0f);
	EXPECT_EQ(agmath::Pow(5.0f, 0.0f), 1.0f);

	EXPECT_EQ(agmath::Sqrt(4.0f), 2.0f);
	EXPECT_EQ(agmath::Sqrt(16.0f), 4.0f);
	EXPECT_EQ(agmath::Sqrt(0.0f), 0.0f);

	EXPECT_EQ(agmath::InvSqrt(4.0f), 0.5f);
	EXPECT_FLOAT_EQ(agmath::InvSqrt(9.0f), 1.0f / 3.0f);
	EXPECT_TRUE(std::isinf(agmath::InvSqrt(0.0f)));
}

TEST(Utilities, Trigonometry)
{
	EXPECT_EQ(agmath::Sin(0.0f), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Sin(agmath::HalfPI), 1.0f);
	EXPECT_EQ(agmath::Cos(0.0f), 1.0f);
	EXPECT_FLOAT_EQ(agmath::Cos(agmath::PI), -1.0f);
	EXPECT_FLOAT_EQ(agmath::Tan(agmath::PI / 4.0f), 1.0f);

	EXPECT_FLOAT_EQ(agmath::Asin(1.0f), agmath::HalfPI);
	EXPECT_FLOAT_EQ(agmath::Acos(1.0f), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Acos(0.0f), agmath::HalfPI);
	EXPECT_FLOAT_EQ(agmath::Atan(1.0f), agmath::PI / 4.0f);

	EXPECT_FLOAT_EQ(agmath::Atan2(1.0f, 0.0f), agmath::HalfPI);
	EXPECT_FLOAT_EQ(agmath::Atan2(0.0f, -1.0f), agmath::PI);
	EXPECT_FLOAT_EQ(agmath::Atan2(-1.0f, 0.0f), -agmath::HalfPI);
}

TEST(Utilities, ExpLog)
{
	EXPECT_EQ(agmath::Exp(0.0f), 1.0f);
	EXPECT_FLOAT_EQ(agmath::Exp(1.0f), 2.718281828f);

	EXPECT_EQ(agmath::Log(1.0f), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Log(2.718281828f), 1.0f);
	EXPECT_FLOAT_EQ(agmath::Log(8.0f, 2.0f), 3.0f);
	EXPECT_FLOAT_EQ(agmath::Log2(8.0f), 3.0f);
	EXPECT_FLOAT_EQ(agmath::Log10(1000.0f), 3.0f);
}
