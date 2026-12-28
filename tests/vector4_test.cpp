#include <gtest/gtest.h>
#include <agmath/vector4.h>

TEST(Vector4, Construction)
{
	agmath::Vector4 zero;
	EXPECT_FLOAT_EQ(zero.x, 0.0f);
	EXPECT_FLOAT_EQ(zero.y, 0.0f);
	EXPECT_FLOAT_EQ(zero.z, 0.0f);
	EXPECT_FLOAT_EQ(zero.w, 0.0f);

	agmath::Vector4 v{ 1.0f, 2.0f, 3.0f, 4.0f };
	EXPECT_FLOAT_EQ(v.x, 1.0f);
	EXPECT_FLOAT_EQ(v.y, 2.0f);
	EXPECT_FLOAT_EQ(v.z, 3.0f);
	EXPECT_FLOAT_EQ(v.w, 4.0f);

	EXPECT_EQ(agmath::Vector4::Zero, (agmath::Vector4{ 0.0f, 0.0f, 0.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector4::One, (agmath::Vector4{ 1.0f, 1.0f, 1.0f, 1.0f }));

	constexpr agmath::Vector4 c{ 1.0f, 2.0f, 3.0f, 4.0f };
	static_assert(c.x == 1.0f && c.y == 2.0f && c.z == 3.0f && c.w == 4.0f, "Vector4 should be constexpr-constructible");
}

TEST(Vector4, Operators)
{
	agmath::Vector4 a{ 1.0f, 2.0f, 3.0f, 4.0f };
	agmath::Vector4 b{ 5.0f, 6.0f, 7.0f, 8.0f };

	EXPECT_FLOAT_EQ(a[0], 1.0f);
	EXPECT_FLOAT_EQ(a[1], 2.0f);
	EXPECT_FLOAT_EQ(a[2], 3.0f);
	EXPECT_FLOAT_EQ(a[3], 4.0f);

	agmath::Vector4 v{ 1.0f, 2.0f, 3.0f, 4.0f };
	v[0] = 10.0f;
	EXPECT_FLOAT_EQ(v.x, 10.0f);
	EXPECT_FLOAT_EQ(v.y, 2.0f);
	EXPECT_FLOAT_EQ(v.z, 3.0f);
	EXPECT_FLOAT_EQ(v.w, 4.0f);

	v[3] = 40.0f;
	EXPECT_FLOAT_EQ(v.x, 10.0f);
	EXPECT_FLOAT_EQ(v.y, 2.0f);
	EXPECT_FLOAT_EQ(v.z, 3.0f);
	EXPECT_FLOAT_EQ(v.w, 40.0f);

	const agmath::Vector4 cv{ 5.0f, 6.0f, 7.0f, 8.0f };
	EXPECT_FLOAT_EQ(cv[0], 5.0f);
	EXPECT_FLOAT_EQ(cv[1], 6.0f);
	EXPECT_FLOAT_EQ(cv[2], 7.0f);
	EXPECT_FLOAT_EQ(cv[3], 8.0f);

	EXPECT_THROW(a[4], std::out_of_range);
	EXPECT_THROW(a[-1], std::out_of_range);

	agmath::Vector4 sum = a + b;
	EXPECT_FLOAT_EQ(sum.x, 6.0f);
	EXPECT_FLOAT_EQ(sum.y, 8.0f);
	EXPECT_FLOAT_EQ(sum.z, 10.0f);
	EXPECT_FLOAT_EQ(sum.w, 12.0f);

	agmath::Vector4 diff = b - a;
	EXPECT_FLOAT_EQ(diff.x, 4.0f);
	EXPECT_FLOAT_EQ(diff.y, 4.0f);
	EXPECT_FLOAT_EQ(diff.z, 4.0f);
	EXPECT_FLOAT_EQ(diff.w, 4.0f);

	agmath::Vector4 neg = -a;
	EXPECT_FLOAT_EQ(neg.x, -1.0f);
	EXPECT_FLOAT_EQ(neg.y, -2.0f);
	EXPECT_FLOAT_EQ(neg.z, -3.0f);
	EXPECT_FLOAT_EQ(neg.w, -4.0f);

	agmath::Vector4 scaled = a * 2.0f;
	EXPECT_FLOAT_EQ(scaled.x, 2.0f);
	EXPECT_FLOAT_EQ(scaled.y, 4.0f);
	EXPECT_FLOAT_EQ(scaled.z, 6.0f);
	EXPECT_FLOAT_EQ(scaled.w, 8.0f);

	agmath::Vector4 scaledLeft = 2.0f * a;
	EXPECT_FLOAT_EQ(scaledLeft.x, 2.0f);
	EXPECT_FLOAT_EQ(scaledLeft.y, 4.0f);
	EXPECT_FLOAT_EQ(scaledLeft.z, 6.0f);
	EXPECT_FLOAT_EQ(scaledLeft.w, 8.0f);

	agmath::Vector4 divided = a / 2.0f;
	EXPECT_FLOAT_EQ(divided.x, 0.5f);
	EXPECT_FLOAT_EQ(divided.y, 1.0f);
	EXPECT_FLOAT_EQ(divided.z, 1.5f);
	EXPECT_FLOAT_EQ(divided.w, 2.0f);

	agmath::Vector4 componentMul = a * b;
	EXPECT_FLOAT_EQ(componentMul.x, 5.0f);
	EXPECT_FLOAT_EQ(componentMul.y, 12.0f);
	EXPECT_FLOAT_EQ(componentMul.z, 21.0f);
	EXPECT_FLOAT_EQ(componentMul.w, 32.0f);

	agmath::Vector4 componentDiv = b / a;
	EXPECT_FLOAT_EQ(componentDiv.x, 5.0f);
	EXPECT_FLOAT_EQ(componentDiv.y, 3.0f);
	EXPECT_FLOAT_EQ(componentDiv.z, 7.0f / 3.0f);
	EXPECT_FLOAT_EQ(componentDiv.w, 2.0f);

	agmath::Vector4 c{ 1.0f, 2.0f, 3.0f, 4.0f };

	c += agmath::Vector4{ 5.0f, 6.0f, 7.0f, 8.0f };
	EXPECT_FLOAT_EQ(c.x, 6.0f);
	EXPECT_FLOAT_EQ(c.y, 8.0f);
	EXPECT_FLOAT_EQ(c.z, 10.0f);
	EXPECT_FLOAT_EQ(c.w, 12.0f);

	c -= agmath::Vector4{ 1.0f, 2.0f, 3.0f, 4.0f };
	EXPECT_FLOAT_EQ(c.x, 5.0f);
	EXPECT_FLOAT_EQ(c.y, 6.0f);
	EXPECT_FLOAT_EQ(c.z, 7.0f);
	EXPECT_FLOAT_EQ(c.w, 8.0f);

	agmath::Vector4 sub{ 10.0f, 20.0f, 30.0f, 40.0f };
	sub -= agmath::Vector4{ 1.0f, 2.0f, 3.0f, 4.0f };
	EXPECT_FLOAT_EQ(sub.x, 9.0f);
	EXPECT_FLOAT_EQ(sub.y, 18.0f);
	EXPECT_FLOAT_EQ(sub.z, 27.0f);
	EXPECT_FLOAT_EQ(sub.w, 36.0f);

	c *= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 10.0f);
	EXPECT_FLOAT_EQ(c.y, 12.0f);
	EXPECT_FLOAT_EQ(c.z, 14.0f);
	EXPECT_FLOAT_EQ(c.w, 16.0f);

	c /= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 5.0f);
	EXPECT_FLOAT_EQ(c.y, 6.0f);
	EXPECT_FLOAT_EQ(c.z, 7.0f);
	EXPECT_FLOAT_EQ(c.w, 8.0f);

	c *= agmath::Vector4{ 2.0f, 0.5f, 1.0f, 2.0f };
	EXPECT_FLOAT_EQ(c.x, 10.0f);
	EXPECT_FLOAT_EQ(c.y, 3.0f);
	EXPECT_FLOAT_EQ(c.z, 7.0f);
	EXPECT_FLOAT_EQ(c.w, 16.0f);

	c /= agmath::Vector4{ 2.0f, 3.0f, 7.0f, 4.0f };
	EXPECT_FLOAT_EQ(c.x, 5.0f);
	EXPECT_FLOAT_EQ(c.y, 1.0f);
	EXPECT_FLOAT_EQ(c.z, 1.0f);
	EXPECT_FLOAT_EQ(c.w, 4.0f);

	agmath::Vector4 d{ 1.0f, 2.0f, 3.0f, 4.0f };
	agmath::Vector4 e{ 1.0f, 2.0f, 3.0f, 4.0f };
	agmath::Vector4 f{ 1.0f, 2.0f, 3.0f, 5.0f };

	EXPECT_TRUE(d == e);
	EXPECT_FALSE(d == f);
	EXPECT_TRUE(d != f);
	EXPECT_FALSE(d != e);

	EXPECT_TRUE(d.IsNearlyEqual(e));
	EXPECT_FALSE(d.IsNearlyEqual(f));
	EXPECT_TRUE(agmath::Vector4::Zero.IsNearlyZero());
	EXPECT_FALSE(d.IsNearlyZero());
}

TEST(Vector4, Length)
{
	agmath::Vector4 v{ 1.0f, 2.0f, 2.0f, 0.0f };
	agmath::Vector4 zero;
	agmath::Vector4 xUnit{ 1.0f, 0.0f, 0.0f, 0.0f };
	agmath::Vector4 yUnit{ 0.0f, 1.0f, 0.0f, 0.0f };
	agmath::Vector4 zUnit{ 0.0f, 0.0f, 1.0f, 0.0f };
	agmath::Vector4 wUnit{ 0.0f, 0.0f, 0.0f, 1.0f };

	EXPECT_FLOAT_EQ(v.Length(), 3.0f);
	EXPECT_FLOAT_EQ(v.LengthSquared(), 9.0f);
	EXPECT_FLOAT_EQ(zero.Length(), 0.0f);
	EXPECT_FLOAT_EQ(xUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(yUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(zUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(wUnit.Length(), 1.0f);

	agmath::Vector4 big{ 3.0f, 4.0f, 0.0f, 0.0f };
	agmath::Vector4 under = agmath::ClampLength(big, 10.0f);
	EXPECT_FLOAT_EQ(under.x, 3.0f);
	EXPECT_FLOAT_EQ(under.y, 4.0f);
	EXPECT_FLOAT_EQ(under.z, 0.0f);
	EXPECT_FLOAT_EQ(under.w, 0.0f);

	agmath::Vector4 over = agmath::ClampLength(big, 2.5f);
	EXPECT_FLOAT_EQ(over.x, 1.5f);
	EXPECT_FLOAT_EQ(over.y, 2.0f);
	EXPECT_FLOAT_EQ(over.z, 0.0f);
	EXPECT_FLOAT_EQ(over.w, 0.0f);
	EXPECT_FLOAT_EQ(over.Length(), 2.5f);
}

TEST(Vector4, Normalize)
{
	agmath::Vector4 v{ 1.0f, 2.0f, 2.0f, 0.0f };
	agmath::Vector4 n = v.GetNormalized();

	EXPECT_NEAR(n.x, 1.0f / 3.0f, 1e-5f);
	EXPECT_NEAR(n.y, 2.0f / 3.0f, 1e-5f);
	EXPECT_NEAR(n.z, 2.0f / 3.0f, 1e-5f);
	EXPECT_FLOAT_EQ(n.w, 0.0f);
	EXPECT_TRUE(n.IsNormalized());

	agmath::Vector4 zero = agmath::Vector4::Zero.GetNormalized();
	EXPECT_FLOAT_EQ(zero.x, 0.0f);
	EXPECT_FLOAT_EQ(zero.y, 0.0f);
	EXPECT_FLOAT_EQ(zero.z, 0.0f);
	EXPECT_FLOAT_EQ(zero.w, 0.0f);

	v.Normalize();
	EXPECT_NEAR(v.x, 1.0f / 3.0f, 1e-5f);
	EXPECT_NEAR(v.y, 2.0f / 3.0f, 1e-5f);
	EXPECT_NEAR(v.z, 2.0f / 3.0f, 1e-5f);
	EXPECT_FLOAT_EQ(v.w, 0.0f);
	EXPECT_TRUE(v.IsNormalized());

	agmath::Vector4 notNormalized{ 1.0f, 2.0f, 2.0f, 0.0f };
	EXPECT_FALSE(notNormalized.IsNormalized());
}

TEST(Vector4, ComponentWise)
{
	agmath::Vector4 a{ -1.0f, 2.0f, -3.0f, 4.0f };
	agmath::Vector4 v{ 3.0f, 5.0f, 7.0f, 9.0f };

	agmath::Vector4 absV = a.GetAbs();
	EXPECT_FLOAT_EQ(absV.x, 1.0f);
	EXPECT_FLOAT_EQ(absV.y, 2.0f);
	EXPECT_FLOAT_EQ(absV.z, 3.0f);
	EXPECT_FLOAT_EQ(absV.w, 4.0f);

	EXPECT_FLOAT_EQ(v.GetMin(), 3.0f);
	EXPECT_FLOAT_EQ(v.GetMax(), 9.0f);

	agmath::Vector4 x{ 1.0f, 5.0f, 3.0f, 7.0f };
	agmath::Vector4 y{ 3.0f, 2.0f, 6.0f, 4.0f };

	agmath::Vector4 minV = agmath::Min(x, y);
	EXPECT_FLOAT_EQ(minV.x, 1.0f);
	EXPECT_FLOAT_EQ(minV.y, 2.0f);
	EXPECT_FLOAT_EQ(minV.z, 3.0f);
	EXPECT_FLOAT_EQ(minV.w, 4.0f);

	agmath::Vector4 maxV = agmath::Max(x, y);
	EXPECT_FLOAT_EQ(maxV.x, 3.0f);
	EXPECT_FLOAT_EQ(maxV.y, 5.0f);
	EXPECT_FLOAT_EQ(maxV.z, 6.0f);
	EXPECT_FLOAT_EQ(maxV.w, 7.0f);

	agmath::Vector4 clamped = agmath::Clamp(
		agmath::Vector4{ 5.0f, -1.0f, 2.0f, 8.0f },
		agmath::Vector4{ 0.0f, 0.0f, 0.0f, 0.0f },
		agmath::Vector4{ 3.0f, 3.0f, 3.0f, 3.0f });
	EXPECT_FLOAT_EQ(clamped.x, 3.0f);
	EXPECT_FLOAT_EQ(clamped.y, 0.0f);
	EXPECT_FLOAT_EQ(clamped.z, 2.0f);
	EXPECT_FLOAT_EQ(clamped.w, 3.0f);

	agmath::Vector4 set;
	set.Set(3.0f, 4.0f, 5.0f, 6.0f);
	EXPECT_FLOAT_EQ(set.x, 3.0f);
	EXPECT_FLOAT_EQ(set.y, 4.0f);
	EXPECT_FLOAT_EQ(set.z, 5.0f);
	EXPECT_FLOAT_EQ(set.w, 6.0f);
}

TEST(Vector4, Dot)
{
	agmath::Vector4 a{ 1.0f, 2.0f, 3.0f, 4.0f };
	agmath::Vector4 b{ 5.0f, 6.0f, 7.0f, 8.0f };
	agmath::Vector4 xUnit{ 1.0f, 0.0f, 0.0f, 0.0f };
	agmath::Vector4 yUnit{ 0.0f, 1.0f, 0.0f, 0.0f };

	EXPECT_FLOAT_EQ(agmath::Dot(a, b), 70.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(a, a), 30.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(xUnit, yUnit), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(xUnit, xUnit), 1.0f);
}

TEST(Vector4, Distance)
{
	agmath::Vector4 origin;
	agmath::Vector4 v{ 1.0f, 2.0f, 2.0f, 0.0f };
	agmath::Vector4 same{ 1.0f, 1.0f, 1.0f, 1.0f };

	EXPECT_FLOAT_EQ(agmath::Distance(origin, v), 3.0f);
	EXPECT_FLOAT_EQ(agmath::DistanceSquared(origin, v), 9.0f);
	EXPECT_FLOAT_EQ(agmath::Distance(same, same), 0.0f);
}

TEST(Vector4, Geometry)
{
	agmath::Vector4 v{ 1.0f, 2.0f, 3.0f, 4.0f };
	agmath::Vector4 xAxis{ 1.0f, 0.0f, 0.0f, 0.0f };
	agmath::Vector4 wAxis{ 0.0f, 0.0f, 0.0f, 1.0f };
	agmath::Vector4 zero;

	agmath::Vector4 projX = agmath::Project(v, xAxis);
	EXPECT_FLOAT_EQ(projX.x, 1.0f);
	EXPECT_FLOAT_EQ(projX.y, 0.0f);
	EXPECT_FLOAT_EQ(projX.z, 0.0f);
	EXPECT_FLOAT_EQ(projX.w, 0.0f);

	agmath::Vector4 projW = agmath::Project(v, wAxis);
	EXPECT_FLOAT_EQ(projW.x, 0.0f);
	EXPECT_FLOAT_EQ(projW.y, 0.0f);
	EXPECT_FLOAT_EQ(projW.z, 0.0f);
	EXPECT_FLOAT_EQ(projW.w, 4.0f);

	agmath::Vector4 projZero = agmath::Project(v, zero);
	EXPECT_FLOAT_EQ(projZero.x, 0.0f);
	EXPECT_FLOAT_EQ(projZero.y, 0.0f);
	EXPECT_FLOAT_EQ(projZero.z, 0.0f);
	EXPECT_FLOAT_EQ(projZero.w, 0.0f);
}

TEST(Vector4, Interpolation)
{
	agmath::Vector4 a{ 0.0f, 0.0f, 0.0f, 0.0f };
	agmath::Vector4 b{ 10.0f, 20.0f, 30.0f, 40.0f };

	agmath::Vector4 mid = agmath::Lerp(a, b, 0.5f);
	EXPECT_FLOAT_EQ(mid.x, 5.0f);
	EXPECT_FLOAT_EQ(mid.y, 10.0f);
	EXPECT_FLOAT_EQ(mid.z, 15.0f);
	EXPECT_FLOAT_EQ(mid.w, 20.0f);

	agmath::Vector4 low = agmath::Lerp(a, b, -0.5f);
	EXPECT_FLOAT_EQ(low.x, 0.0f);
	EXPECT_FLOAT_EQ(low.y, 0.0f);
	EXPECT_FLOAT_EQ(low.z, 0.0f);
	EXPECT_FLOAT_EQ(low.w, 0.0f);

	agmath::Vector4 high = agmath::Lerp(a, b, 1.5f);
	EXPECT_FLOAT_EQ(high.x, 10.0f);
	EXPECT_FLOAT_EQ(high.y, 20.0f);
	EXPECT_FLOAT_EQ(high.z, 30.0f);
	EXPECT_FLOAT_EQ(high.w, 40.0f);

	agmath::Vector4 extrap = agmath::LerpUnclamped(a, b, 2.0f);
	EXPECT_FLOAT_EQ(extrap.x, 20.0f);
	EXPECT_FLOAT_EQ(extrap.y, 40.0f);
	EXPECT_FLOAT_EQ(extrap.z, 60.0f);
	EXPECT_FLOAT_EQ(extrap.w, 80.0f);
}

TEST(Vector4, Movement)
{
	agmath::Vector4 origin;
	agmath::Vector4 target{ 10.0f, 0.0f, 0.0f, 0.0f };

	agmath::Vector4 moved = agmath::MoveTowards(origin, target, 3.0f);
	EXPECT_FLOAT_EQ(moved.x, 3.0f);
	EXPECT_FLOAT_EQ(moved.y, 0.0f);
	EXPECT_FLOAT_EQ(moved.z, 0.0f);
	EXPECT_FLOAT_EQ(moved.w, 0.0f);

	agmath::Vector4 reached = agmath::MoveTowards(origin, target, 15.0f);
	EXPECT_FLOAT_EQ(reached.x, 10.0f);
	EXPECT_FLOAT_EQ(reached.y, 0.0f);
	EXPECT_FLOAT_EQ(reached.z, 0.0f);
	EXPECT_FLOAT_EQ(reached.w, 0.0f);

	agmath::Vector4 same = agmath::MoveTowards(origin, origin, 3.0f);
	EXPECT_FLOAT_EQ(same.x, 0.0f);
	EXPECT_FLOAT_EQ(same.y, 0.0f);
	EXPECT_FLOAT_EQ(same.z, 0.0f);
	EXPECT_FLOAT_EQ(same.w, 0.0f);
}
