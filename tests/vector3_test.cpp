#include <gtest/gtest.h>
#include <agmath/vector3.h>

TEST(Vector3, Construction)
{
	agmath::Vector3 zero;
	EXPECT_FLOAT_EQ(zero.x, 0.0f);
	EXPECT_FLOAT_EQ(zero.y, 0.0f);
	EXPECT_FLOAT_EQ(zero.z, 0.0f);

	agmath::Vector3 v{ 3.0f, 4.0f, 5.0f };
	EXPECT_FLOAT_EQ(v.x, 3.0f);
	EXPECT_FLOAT_EQ(v.y, 4.0f);
	EXPECT_FLOAT_EQ(v.z, 5.0f);

	EXPECT_EQ(agmath::Vector3::Zero, (agmath::Vector3{ 0.0f, 0.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector3::One, (agmath::Vector3{ 1.0f, 1.0f, 1.0f }));
	EXPECT_EQ(agmath::Vector3::Up, (agmath::Vector3{ 0.0f, 1.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector3::Down, (agmath::Vector3{ 0.0f, -1.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector3::Left, (agmath::Vector3{ -1.0f, 0.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector3::Right, (agmath::Vector3{ 1.0f, 0.0f, 0.0f }));
	EXPECT_EQ(agmath::Vector3::Forward, (agmath::Vector3{ 0.0f, 0.0f, 1.0f }));
	EXPECT_EQ(agmath::Vector3::Back, (agmath::Vector3{ 0.0f, 0.0f, -1.0f }));

	constexpr agmath::Vector3 c{ 1.0f, 2.0f, 3.0f };
	static_assert(c.x == 1.0f && c.y == 2.0f && c.z == 3.0f, "Vector3 should be constexpr-constructible");
}

TEST(Vector3, Operators)
{
	agmath::Vector3 a{ 1.0f, 2.0f, 3.0f };
	agmath::Vector3 b{ 4.0f, 5.0f, 6.0f };

	EXPECT_FLOAT_EQ(a[0], 1.0f);
	EXPECT_FLOAT_EQ(a[1], 2.0f);
	EXPECT_FLOAT_EQ(a[2], 3.0f);

	agmath::Vector3 v{ 1.0f, 2.0f, 3.0f };
	v[1] = 10.0f;
	EXPECT_FLOAT_EQ(v.y, 10.0f);

	const agmath::Vector3 cv{ 5.0f, 6.0f, 7.0f };
	EXPECT_FLOAT_EQ(cv[0], 5.0f);
	EXPECT_FLOAT_EQ(cv[1], 6.0f);
	EXPECT_FLOAT_EQ(cv[2], 7.0f);

	EXPECT_THROW(a[3], std::out_of_range);
	EXPECT_THROW(a[-1], std::out_of_range);

	agmath::Vector3 sum = a + b;
	EXPECT_FLOAT_EQ(sum.x, 5.0f);
	EXPECT_FLOAT_EQ(sum.y, 7.0f);
	EXPECT_FLOAT_EQ(sum.z, 9.0f);

	agmath::Vector3 diff = b - a;
	EXPECT_FLOAT_EQ(diff.x, 3.0f);
	EXPECT_FLOAT_EQ(diff.y, 3.0f);
	EXPECT_FLOAT_EQ(diff.z, 3.0f);

	agmath::Vector3 neg = -a;
	EXPECT_FLOAT_EQ(neg.x, -1.0f);
	EXPECT_FLOAT_EQ(neg.y, -2.0f);
	EXPECT_FLOAT_EQ(neg.z, -3.0f);

	agmath::Vector3 scaled = a * 2.0f;
	EXPECT_FLOAT_EQ(scaled.x, 2.0f);
	EXPECT_FLOAT_EQ(scaled.y, 4.0f);
	EXPECT_FLOAT_EQ(scaled.z, 6.0f);

	agmath::Vector3 scaledLeft = 2.0f * a;
	EXPECT_FLOAT_EQ(scaledLeft.x, 2.0f);
	EXPECT_FLOAT_EQ(scaledLeft.y, 4.0f);
	EXPECT_FLOAT_EQ(scaledLeft.z, 6.0f);

	agmath::Vector3 divided = a / 2.0f;
	EXPECT_FLOAT_EQ(divided.x, 0.5f);
	EXPECT_FLOAT_EQ(divided.y, 1.0f);
	EXPECT_FLOAT_EQ(divided.z, 1.5f);

	agmath::Vector3 componentMul = a * b;
	EXPECT_FLOAT_EQ(componentMul.x, 4.0f);
	EXPECT_FLOAT_EQ(componentMul.y, 10.0f);
	EXPECT_FLOAT_EQ(componentMul.z, 18.0f);

	agmath::Vector3 componentDiv = b / a;
	EXPECT_FLOAT_EQ(componentDiv.x, 4.0f);
	EXPECT_FLOAT_EQ(componentDiv.y, 2.5f);
	EXPECT_FLOAT_EQ(componentDiv.z, 2.0f);

	agmath::Vector3 c{ 1.0f, 2.0f, 3.0f };

	c += agmath::Vector3{ 4.0f, 5.0f, 6.0f };
	EXPECT_FLOAT_EQ(c.x, 5.0f);
	EXPECT_FLOAT_EQ(c.y, 7.0f);
	EXPECT_FLOAT_EQ(c.z, 9.0f);

	c -= agmath::Vector3{ 1.0f, 2.0f, 3.0f };
	EXPECT_FLOAT_EQ(c.x, 4.0f);
	EXPECT_FLOAT_EQ(c.y, 5.0f);
	EXPECT_FLOAT_EQ(c.z, 6.0f);

	c *= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 8.0f);
	EXPECT_FLOAT_EQ(c.y, 10.0f);
	EXPECT_FLOAT_EQ(c.z, 12.0f);

	c /= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 4.0f);
	EXPECT_FLOAT_EQ(c.y, 5.0f);
	EXPECT_FLOAT_EQ(c.z, 6.0f);

	c *= agmath::Vector3{ 2.0f, 0.5f, 3.0f };
	EXPECT_FLOAT_EQ(c.x, 8.0f);
	EXPECT_FLOAT_EQ(c.y, 2.5f);
	EXPECT_FLOAT_EQ(c.z, 18.0f);

	c /= agmath::Vector3{ 2.0f, 5.0f, 3.0f };
	EXPECT_FLOAT_EQ(c.x, 4.0f);
	EXPECT_FLOAT_EQ(c.y, 0.5f);
	EXPECT_FLOAT_EQ(c.z, 6.0f);

	agmath::Vector3 d{ 1.0f, 2.0f, 3.0f };
	agmath::Vector3 e{ 1.0f, 2.0f, 3.0f };
	agmath::Vector3 f{ 1.0f, 2.0f, 4.0f };

	EXPECT_TRUE(d == e);
	EXPECT_FALSE(d == f);
	EXPECT_TRUE(d != f);
	EXPECT_FALSE(d != e);

	EXPECT_TRUE(d.IsNearlyEqual(e));
	EXPECT_FALSE(d.IsNearlyEqual(f));
	EXPECT_TRUE(agmath::Vector3::Zero.IsNearlyZero());
	EXPECT_FALSE(d.IsNearlyZero());
}

TEST(Vector3, Length)
{
	agmath::Vector3 v{ 2.0f, 3.0f, 6.0f };
	agmath::Vector3 zero;
	agmath::Vector3 xUnit{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 yUnit{ 0.0f, 1.0f, 0.0f };
	agmath::Vector3 zUnit{ 0.0f, 0.0f, 1.0f };

	EXPECT_FLOAT_EQ(v.Length(), 7.0f);
	EXPECT_FLOAT_EQ(v.LengthSquared(), 49.0f);
	EXPECT_FLOAT_EQ(zero.Length(), 0.0f);
	EXPECT_FLOAT_EQ(xUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(yUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(zUnit.Length(), 1.0f);

	agmath::Vector3 under = agmath::ClampLength(v, 10.0f);
	EXPECT_FLOAT_EQ(under.x, 2.0f);
	EXPECT_FLOAT_EQ(under.y, 3.0f);
	EXPECT_FLOAT_EQ(under.z, 6.0f);

	agmath::Vector3 over = agmath::ClampLength(v, 3.5f);
	EXPECT_FLOAT_EQ(over.x, 1.0f);
	EXPECT_FLOAT_EQ(over.y, 1.5f);
	EXPECT_FLOAT_EQ(over.z, 3.0f);
	EXPECT_FLOAT_EQ(over.Length(), 3.5f);
}

TEST(Vector3, Normalize)
{
	agmath::Vector3 v{ 2.0f, 3.0f, 6.0f };
	agmath::Vector3 n = v.GetNormalized();

	EXPECT_NEAR(n.x, 2.0f / 7.0f, 1e-5f);
	EXPECT_NEAR(n.y, 3.0f / 7.0f, 1e-5f);
	EXPECT_NEAR(n.z, 6.0f / 7.0f, 1e-5f);
	EXPECT_TRUE(n.IsNormalized());

	agmath::Vector3 zero = agmath::Vector3::Zero.GetNormalized();
	EXPECT_FLOAT_EQ(zero.x, 0.0f);
	EXPECT_FLOAT_EQ(zero.y, 0.0f);
	EXPECT_FLOAT_EQ(zero.z, 0.0f);

	v.Normalize();
	EXPECT_NEAR(v.x, 2.0f / 7.0f, 1e-5f);
	EXPECT_NEAR(v.y, 3.0f / 7.0f, 1e-5f);
	EXPECT_NEAR(v.z, 6.0f / 7.0f, 1e-5f);
	EXPECT_TRUE(v.IsNormalized());

	agmath::Vector3 notNormalized{ 2.0f, 3.0f, 6.0f };
	EXPECT_FALSE(notNormalized.IsNormalized());
}

TEST(Vector3, ComponentWise)
{
	agmath::Vector3 a{ -1.0f, 2.0f, -3.0f };
	agmath::Vector3 v{ 3.0f, 5.0f, 7.0f };

	agmath::Vector3 absV = a.GetAbs();
	EXPECT_FLOAT_EQ(absV.x, 1.0f);
	EXPECT_FLOAT_EQ(absV.y, 2.0f);
	EXPECT_FLOAT_EQ(absV.z, 3.0f);

	EXPECT_FLOAT_EQ(v.GetMin(), 3.0f);
	EXPECT_FLOAT_EQ(v.GetMax(), 7.0f);

	agmath::Vector3 x{ 1.0f, 5.0f, 3.0f };
	agmath::Vector3 y{ 3.0f, 2.0f, 6.0f };

	agmath::Vector3 minV = agmath::Min(x, y);
	EXPECT_FLOAT_EQ(minV.x, 1.0f);
	EXPECT_FLOAT_EQ(minV.y, 2.0f);
	EXPECT_FLOAT_EQ(minV.z, 3.0f);

	agmath::Vector3 maxV = agmath::Max(x, y);
	EXPECT_FLOAT_EQ(maxV.x, 3.0f);
	EXPECT_FLOAT_EQ(maxV.y, 5.0f);
	EXPECT_FLOAT_EQ(maxV.z, 6.0f);

	agmath::Vector3 clamped = agmath::Clamp(
		agmath::Vector3{ 5.0f, -1.0f, 2.0f },
		agmath::Vector3{ 0.0f, 0.0f, 0.0f },
		agmath::Vector3{ 3.0f, 3.0f, 3.0f });
	EXPECT_FLOAT_EQ(clamped.x, 3.0f);
	EXPECT_FLOAT_EQ(clamped.y, 0.0f);
	EXPECT_FLOAT_EQ(clamped.z, 2.0f);

	agmath::Vector3 set;
	set.Set(3.0f, 4.0f, 5.0f);
	EXPECT_FLOAT_EQ(set.x, 3.0f);
	EXPECT_FLOAT_EQ(set.y, 4.0f);
	EXPECT_FLOAT_EQ(set.z, 5.0f);
}

TEST(Vector3, DotCross)
{
	agmath::Vector3 a{ 1.0f, 2.0f, 3.0f };
	agmath::Vector3 b{ 4.0f, 5.0f, 6.0f };
	agmath::Vector3 xAxis{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 yAxis{ 0.0f, 1.0f, 0.0f };
	agmath::Vector3 zAxis{ 0.0f, 0.0f, 1.0f };

	EXPECT_FLOAT_EQ(agmath::Dot(a, b), 32.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(a, a), 14.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(xAxis, yAxis), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(xAxis, xAxis), 1.0f);

	agmath::Vector3 xy = agmath::Cross(xAxis, yAxis);
	EXPECT_FLOAT_EQ(xy.x, 0.0f);
	EXPECT_FLOAT_EQ(xy.y, 0.0f);
	EXPECT_FLOAT_EQ(xy.z, 1.0f);

	agmath::Vector3 yz = agmath::Cross(yAxis, zAxis);
	EXPECT_FLOAT_EQ(yz.x, 1.0f);
	EXPECT_FLOAT_EQ(yz.y, 0.0f);
	EXPECT_FLOAT_EQ(yz.z, 0.0f);

	agmath::Vector3 zx = agmath::Cross(zAxis, xAxis);
	EXPECT_FLOAT_EQ(zx.x, 0.0f);
	EXPECT_FLOAT_EQ(zx.y, 1.0f);
	EXPECT_FLOAT_EQ(zx.z, 0.0f);

	agmath::Vector3 yx = agmath::Cross(yAxis, xAxis);
	EXPECT_FLOAT_EQ(yx.x, 0.0f);
	EXPECT_FLOAT_EQ(yx.y, 0.0f);
	EXPECT_FLOAT_EQ(yx.z, -1.0f);

	agmath::Vector3 self = agmath::Cross(a, a);
	EXPECT_FLOAT_EQ(self.x, 0.0f);
	EXPECT_FLOAT_EQ(self.y, 0.0f);
	EXPECT_FLOAT_EQ(self.z, 0.0f);
}

TEST(Vector3, Distance)
{
	agmath::Vector3 origin;
	agmath::Vector3 v{ 2.0f, 3.0f, 6.0f };
	agmath::Vector3 same{ 1.0f, 1.0f, 1.0f };

	EXPECT_FLOAT_EQ(agmath::Distance(origin, v), 7.0f);
	EXPECT_FLOAT_EQ(agmath::DistanceSquared(origin, v), 49.0f);
	EXPECT_FLOAT_EQ(agmath::Distance(same, same), 0.0f);
}

TEST(Vector3, Geometry)
{
	agmath::Vector3 v{ 1.0f, 2.0f, 3.0f };
	agmath::Vector3 xAxis{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 yAxis{ 0.0f, 1.0f, 0.0f };
	agmath::Vector3 zAxis{ 0.0f, 0.0f, 1.0f };
	agmath::Vector3 zero;

	agmath::Vector3 refl = agmath::Reflect(agmath::Vector3{ 1.0f, -1.0f, 0.0f }, yAxis);
	EXPECT_FLOAT_EQ(refl.x, 1.0f);
	EXPECT_FLOAT_EQ(refl.y, 1.0f);
	EXPECT_FLOAT_EQ(refl.z, 0.0f);

	agmath::Vector3 reflZero = agmath::Reflect(xAxis, zero);
	EXPECT_FLOAT_EQ(reflZero.x, 1.0f);
	EXPECT_FLOAT_EQ(reflZero.y, 0.0f);
	EXPECT_FLOAT_EQ(reflZero.z, 0.0f);

	agmath::Vector3 projX = agmath::Project(v, xAxis);
	EXPECT_FLOAT_EQ(projX.x, 1.0f);
	EXPECT_FLOAT_EQ(projX.y, 0.0f);
	EXPECT_FLOAT_EQ(projX.z, 0.0f);

	agmath::Vector3 projY = agmath::Project(v, yAxis);
	EXPECT_FLOAT_EQ(projY.x, 0.0f);
	EXPECT_FLOAT_EQ(projY.y, 2.0f);
	EXPECT_FLOAT_EQ(projY.z, 0.0f);

	agmath::Vector3 projZero = agmath::Project(v, zero);
	EXPECT_FLOAT_EQ(projZero.x, 0.0f);
	EXPECT_FLOAT_EQ(projZero.y, 0.0f);
	EXPECT_FLOAT_EQ(projZero.z, 0.0f);

	agmath::Vector3 onPlane = agmath::ProjectOnPlane(v, yAxis);
	EXPECT_FLOAT_EQ(onPlane.x, 1.0f);
	EXPECT_FLOAT_EQ(onPlane.y, 0.0f);
	EXPECT_FLOAT_EQ(onPlane.z, 3.0f);

	agmath::Vector3 onPlaneX = agmath::ProjectOnPlane(v, xAxis);
	EXPECT_FLOAT_EQ(onPlaneX.x, 0.0f);
	EXPECT_FLOAT_EQ(onPlaneX.y, 2.0f);
	EXPECT_FLOAT_EQ(onPlaneX.z, 3.0f);

	agmath::Vector3 onPlaneZ = agmath::ProjectOnPlane(v, zAxis);
	EXPECT_FLOAT_EQ(onPlaneZ.x, 1.0f);
	EXPECT_FLOAT_EQ(onPlaneZ.y, 2.0f);
	EXPECT_FLOAT_EQ(onPlaneZ.z, 0.0f);
}

TEST(Vector3, OrthoNormalize)
{
	agmath::Vector3 normal{ 0.0f, 1.0f, 1.0f };
	agmath::Vector3 tangent{ 1.0f, 0.0f, 0.0f };
	agmath::OrthoNormalize(normal, tangent);

	EXPECT_NEAR(normal.Length(), 1.0f, 1e-5f);
	EXPECT_NEAR(tangent.Length(), 1.0f, 1e-5f);
	EXPECT_NEAR(agmath::Dot(normal, tangent), 0.0f, 1e-5f);

	agmath::Vector3 n{ 0.0f, 1.0f, 1.0f };
	agmath::Vector3 t{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 b;
	agmath::OrthoNormalize(n, t, b);

	EXPECT_NEAR(n.Length(), 1.0f, 1e-5f);
	EXPECT_NEAR(t.Length(), 1.0f, 1e-5f);
	EXPECT_NEAR(b.Length(), 1.0f, 1e-5f);
	EXPECT_NEAR(agmath::Dot(n, t), 0.0f, 1e-5f);
	EXPECT_NEAR(agmath::Dot(n, b), 0.0f, 1e-5f);
	EXPECT_NEAR(agmath::Dot(t, b), 0.0f, 1e-5f);

	agmath::Vector3 expectedB = agmath::Cross(n, t);
	EXPECT_NEAR(b.x, expectedB.x, 1e-5f);
	EXPECT_NEAR(b.y, expectedB.y, 1e-5f);
	EXPECT_NEAR(b.z, expectedB.z, 1e-5f);
}

TEST(Vector3, Angle)
{
	agmath::Vector3 xAxis{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 yAxis{ 0.0f, 1.0f, 0.0f };
	agmath::Vector3 zAxis{ 0.0f, 0.0f, 1.0f };
	agmath::Vector3 negXAxis{ -1.0f, 0.0f, 0.0f };
	agmath::Vector3 zero;

	EXPECT_NEAR(agmath::Angle(xAxis, yAxis), 90.0f, 1e-4f);
	EXPECT_NEAR(agmath::Angle(xAxis, zAxis), 90.0f, 1e-4f);
	EXPECT_NEAR(agmath::Angle(yAxis, zAxis), 90.0f, 1e-4f);
	EXPECT_NEAR(agmath::Angle(xAxis, negXAxis), 180.0f, 1e-4f);
	EXPECT_NEAR(agmath::Angle(xAxis, xAxis), 0.0f, 1e-4f);
	EXPECT_FLOAT_EQ(agmath::Angle(xAxis, zero), 0.0f);
	EXPECT_FLOAT_EQ(agmath::Angle(zero, yAxis), 0.0f);
}

TEST(Vector3, SignedAngle)
{
	agmath::Vector3 xAxis{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 yAxis{ 0.0f, 1.0f, 0.0f };
	agmath::Vector3 zAxis{ 0.0f, 0.0f, 1.0f };
	agmath::Vector3 negZAxis{ 0.0f, 0.0f, -1.0f };
	agmath::Vector3 negXAxis{ -1.0f, 0.0f, 0.0f };
	agmath::Vector3 zero;

	EXPECT_NEAR(agmath::SignedAngle(xAxis, yAxis, zAxis), 90.0f, 1e-4f);
	EXPECT_NEAR(agmath::SignedAngle(xAxis, yAxis, negZAxis), -90.0f, 1e-4f);
	EXPECT_NEAR(agmath::SignedAngle(xAxis, xAxis, zAxis), 0.0f, 1e-4f);
	EXPECT_NEAR(agmath::SignedAngle(xAxis, negXAxis, zAxis), 180.0f, 1e-4f);
	EXPECT_FLOAT_EQ(agmath::SignedAngle(xAxis, zero, zAxis), 0.0f);
	EXPECT_FLOAT_EQ(agmath::SignedAngle(zero, yAxis, zAxis), 0.0f);
}

TEST(Vector3, Interpolation)
{
	agmath::Vector3 a{ 0.0f, 0.0f, 0.0f };
	agmath::Vector3 b{ 10.0f, 20.0f, 30.0f };

	agmath::Vector3 mid = agmath::Lerp(a, b, 0.5f);
	EXPECT_FLOAT_EQ(mid.x, 5.0f);
	EXPECT_FLOAT_EQ(mid.y, 10.0f);
	EXPECT_FLOAT_EQ(mid.z, 15.0f);

	agmath::Vector3 low = agmath::Lerp(a, b, -0.5f);
	EXPECT_FLOAT_EQ(low.x, 0.0f);
	EXPECT_FLOAT_EQ(low.y, 0.0f);
	EXPECT_FLOAT_EQ(low.z, 0.0f);

	agmath::Vector3 high = agmath::Lerp(a, b, 1.5f);
	EXPECT_FLOAT_EQ(high.x, 10.0f);
	EXPECT_FLOAT_EQ(high.y, 20.0f);
	EXPECT_FLOAT_EQ(high.z, 30.0f);

	agmath::Vector3 extrap = agmath::LerpUnclamped(a, b, 2.0f);
	EXPECT_FLOAT_EQ(extrap.x, 20.0f);
	EXPECT_FLOAT_EQ(extrap.y, 40.0f);
	EXPECT_FLOAT_EQ(extrap.z, 60.0f);
}

TEST(Vector3, Movement)
{
	agmath::Vector3 origin;
	agmath::Vector3 target{ 10.0f, 0.0f, 0.0f };

	agmath::Vector3 moved = agmath::MoveTowards(origin, target, 3.0f);
	EXPECT_FLOAT_EQ(moved.x, 3.0f);
	EXPECT_FLOAT_EQ(moved.y, 0.0f);
	EXPECT_FLOAT_EQ(moved.z, 0.0f);

	agmath::Vector3 reached = agmath::MoveTowards(origin, target, 15.0f);
	EXPECT_FLOAT_EQ(reached.x, 10.0f);
	EXPECT_FLOAT_EQ(reached.y, 0.0f);
	EXPECT_FLOAT_EQ(reached.z, 0.0f);

	agmath::Vector3 same = agmath::MoveTowards(origin, origin, 3.0f);
	EXPECT_FLOAT_EQ(same.x, 0.0f);
	EXPECT_FLOAT_EQ(same.y, 0.0f);
	EXPECT_FLOAT_EQ(same.z, 0.0f);
}
