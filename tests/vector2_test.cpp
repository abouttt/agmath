#include <gtest/gtest.h>
#include <agmath/vector2.h>

TEST(Vector2, Construction)
{
	agmath::Vector2 zero;
	EXPECT_FLOAT_EQ(zero.x, 0.0f);
	EXPECT_FLOAT_EQ(zero.y, 0.0f);

	agmath::Vector2 v{ 3.0f, 4.0f };
	EXPECT_FLOAT_EQ(v.x, 3.0f);
	EXPECT_FLOAT_EQ(v.y, 4.0f);

	EXPECT_EQ(agmath::Vector2::Zero, (agmath::Vector2{ 0.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector2::One, (agmath::Vector2{ 1.0f, 1.0f }));
	EXPECT_EQ(agmath::Vector2::Up, (agmath::Vector2{ 0.0f, 1.0f }));
	EXPECT_EQ(agmath::Vector2::Down, (agmath::Vector2{ 0.0f, -1.0f }));
	EXPECT_EQ(agmath::Vector2::Left, (agmath::Vector2{ -1.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector2::Right, (agmath::Vector2{ 1.0f, 0.0f }));

	constexpr agmath::Vector2 c{ 1.0f, 2.0f };
	static_assert(c.x == 1.0f && c.y == 2.0f, "Vector2 should be constexpr-constructible");
}

TEST(Vector2, Operators)
{
	agmath::Vector2 a{ 1.0f, 2.0f };
	agmath::Vector2 b{ 3.0f, 4.0f };

	EXPECT_FLOAT_EQ(a[0], 1.0f);
	EXPECT_FLOAT_EQ(a[1], 2.0f);

	agmath::Vector2 v{ 3.0f, 4.0f };
	v[0] = 10.0f;
	EXPECT_FLOAT_EQ(v.x, 10.0f);

	const agmath::Vector2 cv{ 5.0f, 6.0f };
	EXPECT_FLOAT_EQ(cv[0], 5.0f);
	EXPECT_FLOAT_EQ(cv[1], 6.0f);

	EXPECT_THROW(a[2], std::out_of_range);
	EXPECT_THROW(a[-1], std::out_of_range);

	agmath::Vector2 sum = a + b;
	EXPECT_FLOAT_EQ(sum.x, 4.0f);
	EXPECT_FLOAT_EQ(sum.y, 6.0f);

	agmath::Vector2 diff = b - a;
	EXPECT_FLOAT_EQ(diff.x, 2.0f);
	EXPECT_FLOAT_EQ(diff.y, 2.0f);

	agmath::Vector2 neg = -a;
	EXPECT_FLOAT_EQ(neg.x, -1.0f);
	EXPECT_FLOAT_EQ(neg.y, -2.0f);

	agmath::Vector2 scaled = a * 2.0f;
	EXPECT_FLOAT_EQ(scaled.x, 2.0f);
	EXPECT_FLOAT_EQ(scaled.y, 4.0f);

	agmath::Vector2 scaledLeft = 2.0f * a;
	EXPECT_FLOAT_EQ(scaledLeft.x, 2.0f);
	EXPECT_FLOAT_EQ(scaledLeft.y, 4.0f);

	agmath::Vector2 divided = a / 2.0f;
	EXPECT_FLOAT_EQ(divided.x, 0.5f);
	EXPECT_FLOAT_EQ(divided.y, 1.0f);

	agmath::Vector2 componentMul = a * b;
	EXPECT_FLOAT_EQ(componentMul.x, 3.0f);
	EXPECT_FLOAT_EQ(componentMul.y, 8.0f);

	agmath::Vector2 componentDiv = b / a;
	EXPECT_FLOAT_EQ(componentDiv.x, 3.0f);
	EXPECT_FLOAT_EQ(componentDiv.y, 2.0f);

	agmath::Vector2 c{ 1.0f, 2.0f };

	c += agmath::Vector2{ 3.0f, 4.0f };
	EXPECT_FLOAT_EQ(c.x, 4.0f);
	EXPECT_FLOAT_EQ(c.y, 6.0f);

	c -= agmath::Vector2{ 1.0f, 2.0f };
	EXPECT_FLOAT_EQ(c.x, 3.0f);
	EXPECT_FLOAT_EQ(c.y, 4.0f);

	c *= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 6.0f);
	EXPECT_FLOAT_EQ(c.y, 8.0f);

	c /= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 3.0f);
	EXPECT_FLOAT_EQ(c.y, 4.0f);

	c *= agmath::Vector2{ 2.0f, 0.5f };
	EXPECT_FLOAT_EQ(c.x, 6.0f);
	EXPECT_FLOAT_EQ(c.y, 2.0f);

	c /= agmath::Vector2{ 2.0f, 2.0f };
	EXPECT_FLOAT_EQ(c.x, 3.0f);
	EXPECT_FLOAT_EQ(c.y, 1.0f);

	agmath::Vector2 d{ 1.0f, 2.0f };
	agmath::Vector2 e{ 1.0f, 2.0f };
	agmath::Vector2 f{ 1.0f, 3.0f };

	EXPECT_TRUE(d == e);
	EXPECT_FALSE(d == f);
	EXPECT_TRUE(d != f);
	EXPECT_FALSE(d != e);

	EXPECT_TRUE(d.IsNearlyEqual(e));
	EXPECT_FALSE(d.IsNearlyEqual(f));
	EXPECT_TRUE(agmath::Vector2::Zero.IsNearlyZero());
	EXPECT_FALSE(d.IsNearlyZero());
}

TEST(Vector2, Length)
{
	agmath::Vector2 v{ 3.0f, 4.0f };
	agmath::Vector2 zero;
	agmath::Vector2 xUnit{ 1.0f, 0.0f };
	agmath::Vector2 yUnit{ 0.0f, 1.0f };

	EXPECT_FLOAT_EQ(v.Length(), 5.0f);
	EXPECT_FLOAT_EQ(v.LengthSquared(), 25.0f);
	EXPECT_FLOAT_EQ(zero.Length(), 0.0f);
	EXPECT_FLOAT_EQ(xUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(yUnit.Length(), 1.0f);

	agmath::Vector2 under = agmath::ClampLength(v, 10.0f);
	EXPECT_FLOAT_EQ(under.x, 3.0f);
	EXPECT_FLOAT_EQ(under.y, 4.0f);

	agmath::Vector2 over = agmath::ClampLength(v, 2.5f);
	EXPECT_FLOAT_EQ(over.x, 1.5f);
	EXPECT_FLOAT_EQ(over.y, 2.0f);
	EXPECT_FLOAT_EQ(over.Length(), 2.5f);
}

TEST(Vector2, Normalize)
{
	agmath::Vector2 v{ 3.0f, 4.0f };
	agmath::Vector2 n = v.GetNormalized();

	EXPECT_FLOAT_EQ(n.x, 0.6f);
	EXPECT_FLOAT_EQ(n.y, 0.8f);
	EXPECT_TRUE(n.IsNormalized());

	agmath::Vector2 zero = agmath::Vector2::Zero.GetNormalized();
	EXPECT_FLOAT_EQ(zero.x, 0.0f);
	EXPECT_FLOAT_EQ(zero.y, 0.0f);

	v.Normalize();
	EXPECT_FLOAT_EQ(v.x, 0.6f);
	EXPECT_FLOAT_EQ(v.y, 0.8f);
	EXPECT_TRUE(v.IsNormalized());

	agmath::Vector2 notNormalized{ 3.0f, 4.0f };
	EXPECT_FALSE(notNormalized.IsNormalized());
}

TEST(Vector2, ComponentWise)
{
	agmath::Vector2 a{ -3.0f, 4.0f };
	agmath::Vector2 v{ 3.0f, 5.0f };

	agmath::Vector2 absV = a.GetAbs();
	EXPECT_FLOAT_EQ(absV.x, 3.0f);
	EXPECT_FLOAT_EQ(absV.y, 4.0f);

	EXPECT_FLOAT_EQ(v.GetMin(), 3.0f);
	EXPECT_FLOAT_EQ(v.GetMax(), 5.0f);

	agmath::Vector2 x{ 1.0f, 5.0f };
	agmath::Vector2 y{ 3.0f, 2.0f };

	agmath::Vector2 minV = agmath::Min(x, y);
	EXPECT_FLOAT_EQ(minV.x, 1.0f);
	EXPECT_FLOAT_EQ(minV.y, 2.0f);

	agmath::Vector2 maxV = agmath::Max(x, y);
	EXPECT_FLOAT_EQ(maxV.x, 3.0f);
	EXPECT_FLOAT_EQ(maxV.y, 5.0f);

	agmath::Vector2 clamped = agmath::Clamp(
		agmath::Vector2{ 5.0f, -1.0f },
		agmath::Vector2{ 0.0f, 0.0f },
		agmath::Vector2{ 3.0f, 3.0f });
	EXPECT_FLOAT_EQ(clamped.x, 3.0f);
	EXPECT_FLOAT_EQ(clamped.y, 0.0f);

	agmath::Vector2 set;
	set.Set(3.0f, 4.0f);
	EXPECT_FLOAT_EQ(set.x, 3.0f);
	EXPECT_FLOAT_EQ(set.y, 4.0f);
}

TEST(Vector2, DotCross)
{
	agmath::Vector2 a{ 1.0f, 2.0f };
	agmath::Vector2 b{ 3.0f, 4.0f };
	agmath::Vector2 xUnit{ 1.0f, 0.0f };
	agmath::Vector2 yUnit{ 0.0f, 1.0f };

	EXPECT_FLOAT_EQ(agmath::Dot(a, b), 11.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(a, a), 5.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(xUnit, yUnit), 0.0f);

	EXPECT_FLOAT_EQ(agmath::Cross(a, b), -2.0f);
	EXPECT_FLOAT_EQ(agmath::Cross(a, a), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Cross(xUnit, yUnit), 1.0f);
}

TEST(Vector2, Distance)
{
	agmath::Vector2 origin;
	agmath::Vector2 v{ 3.0f, 4.0f };
	agmath::Vector2 same{ 1.0f, 1.0f };

	EXPECT_FLOAT_EQ(agmath::Distance(origin, v), 5.0f);
	EXPECT_FLOAT_EQ(agmath::DistanceSquared(origin, v), 25.0f);
	EXPECT_FLOAT_EQ(agmath::Distance(same, same), 0.0f);
}

TEST(Vector2, Geometry)
{
	agmath::Vector2 v{ 3.0f, 4.0f };
	agmath::Vector2 xAxis{ 1.0f, 0.0f };
	agmath::Vector2 yAxis{ 0.0f, 1.0f };
	agmath::Vector2 zero;

	agmath::Vector2 perp = agmath::Perpendicular(v);
	EXPECT_FLOAT_EQ(perp.x, -4.0f);
	EXPECT_FLOAT_EQ(perp.y, 3.0f);

	agmath::Vector2 refl = agmath::Reflect(agmath::Vector2{ 1.0f, -1.0f }, yAxis);
	EXPECT_FLOAT_EQ(refl.x, 1.0f);
	EXPECT_FLOAT_EQ(refl.y, 1.0f);

	agmath::Vector2 reflZero = agmath::Reflect(xAxis, zero);
	EXPECT_FLOAT_EQ(reflZero.x, 1.0f);
	EXPECT_FLOAT_EQ(reflZero.y, 0.0f);

	agmath::Vector2 projX = agmath::Project(v, xAxis);
	EXPECT_FLOAT_EQ(projX.x, 3.0f);
	EXPECT_FLOAT_EQ(projX.y, 0.0f);

	agmath::Vector2 projY = agmath::Project(v, yAxis);
	EXPECT_FLOAT_EQ(projY.x, 0.0f);
	EXPECT_FLOAT_EQ(projY.y, 4.0f);

	agmath::Vector2 projZero = agmath::Project(v, zero);
	EXPECT_FLOAT_EQ(projZero.x, 0.0f);
	EXPECT_FLOAT_EQ(projZero.y, 0.0f);
}

TEST(Vector2, Angle)
{
	agmath::Vector2 xAxis{ 1.0f, 0.0f };
	agmath::Vector2 yAxis{ 0.0f, 1.0f };
	agmath::Vector2 negXAxis{ -1.0f, 0.0f };
	agmath::Vector2 zero;

	EXPECT_NEAR(agmath::Angle(xAxis, yAxis), 90.0f, 1e-4f);
	EXPECT_NEAR(agmath::Angle(xAxis, negXAxis), 180.0f, 1e-4f);
	EXPECT_NEAR(agmath::Angle(xAxis, xAxis), 0.0f, 1e-4f);
	EXPECT_FLOAT_EQ(agmath::Angle(xAxis, zero), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Angle(zero, yAxis), 0.0f);
}

TEST(Vector2, SignedAngle)
{
	agmath::Vector2 xAxis{ 1.0f, 0.0f };
	agmath::Vector2 yAxis{ 0.0f, 1.0f };
	agmath::Vector2 negYAxis{ 0.0f, -1.0f };
	agmath::Vector2 negXAxis{ -1.0f, 0.0f };
	agmath::Vector2 zero;

	EXPECT_NEAR(agmath::SignedAngle(xAxis, yAxis), 90.0f, 1e-4f);
	EXPECT_NEAR(agmath::SignedAngle(xAxis, negYAxis), -90.0f, 1e-4f);
	EXPECT_NEAR(agmath::SignedAngle(xAxis, negXAxis), 180.0f, 1e-4f);
	EXPECT_FLOAT_EQ(agmath::SignedAngle(xAxis, zero), 0.0f);
}

TEST(Vector2, Interpolation)
{
	agmath::Vector2 a{ 0.0f, 0.0f };
	agmath::Vector2 b{ 10.0f, 20.0f };

	agmath::Vector2 mid = agmath::Lerp(a, b, 0.5f);
	EXPECT_FLOAT_EQ(mid.x, 5.0f);
	EXPECT_FLOAT_EQ(mid.y, 10.0f);

	agmath::Vector2 low = agmath::Lerp(a, b, -0.5f);
	EXPECT_FLOAT_EQ(low.x, 0.0f);
	EXPECT_FLOAT_EQ(low.y, 0.0f);

	agmath::Vector2 high = agmath::Lerp(a, b, 1.5f);
	EXPECT_FLOAT_EQ(high.x, 10.0f);
	EXPECT_FLOAT_EQ(high.y, 20.0f);

	agmath::Vector2 extrap = agmath::LerpUnclamped(a, b, 2.0f);
	EXPECT_FLOAT_EQ(extrap.x, 20.0f);
	EXPECT_FLOAT_EQ(extrap.y, 40.0f);
}

TEST(Vector2, Movement)
{
	agmath::Vector2 origin;
	agmath::Vector2 target{ 10.0f, 0.0f };

	agmath::Vector2 moved = agmath::MoveTowards(origin, target, 3.0f);
	EXPECT_FLOAT_EQ(moved.x, 3.0f);
	EXPECT_FLOAT_EQ(moved.y, 0.0f);

	agmath::Vector2 reached = agmath::MoveTowards(origin, target, 15.0f);
	EXPECT_FLOAT_EQ(reached.x, 10.0f);
	EXPECT_FLOAT_EQ(reached.y, 0.0f);

	agmath::Vector2 same = agmath::MoveTowards(origin, origin, 3.0f);
	EXPECT_FLOAT_EQ(same.x, 0.0f);
	EXPECT_FLOAT_EQ(same.y, 0.0f);
}
