#include <gtest/gtest.h>
#include <agmath/quaternion.h>

TEST(Quaternion, Construction)
{
	agmath::Quaternion zero;
	EXPECT_FLOAT_EQ(zero.x, 0.0f);
	EXPECT_FLOAT_EQ(zero.y, 0.0f);
	EXPECT_FLOAT_EQ(zero.z, 0.0f);
	EXPECT_FLOAT_EQ(zero.w, 0.0f);

	EXPECT_FLOAT_EQ(agmath::Quaternion::Identity.x, 0.0f);
	EXPECT_FLOAT_EQ(agmath::Quaternion::Identity.y, 0.0f);
	EXPECT_FLOAT_EQ(agmath::Quaternion::Identity.z, 0.0f);
	EXPECT_FLOAT_EQ(agmath::Quaternion::Identity.w, 1.0f);

	constexpr agmath::Quaternion c{ 1.0f, 2.0f, 3.0f, 4.0f };
	static_assert(c.x == 1.0f && c.y == 2.0f && c.z == 3.0f && c.w == 4.0f, "Quaternion should be constexpr-constructible");
}

TEST(Quaternion, Operators)
{
	agmath::Quaternion a{ 1.0f, 2.0f, 3.0f, 4.0f };
	agmath::Quaternion b{ 5.0f, 6.0f, 7.0f, 8.0f };

	EXPECT_FLOAT_EQ(a[0], 1.0f);
	EXPECT_FLOAT_EQ(a[1], 2.0f);
	EXPECT_FLOAT_EQ(a[2], 3.0f);
	EXPECT_FLOAT_EQ(a[3], 4.0f);

	agmath::Quaternion e{ 1.0f, 2.0f, 3.0f, 4.0f };
	e[1] = 20.0f;
	EXPECT_FLOAT_EQ(e.x, 1.0f);
	EXPECT_FLOAT_EQ(e.y, 20.0f);
	EXPECT_FLOAT_EQ(e.z, 3.0f);
	EXPECT_FLOAT_EQ(e.w, 4.0f);

	EXPECT_THROW(a[4], std::out_of_range);
	EXPECT_THROW(a[-1], std::out_of_range);

	EXPECT_TRUE(a == a);
	EXPECT_FALSE(a == b);
	EXPECT_TRUE(a != b);
	EXPECT_FALSE(a != a);

	agmath::Quaternion sum = a + b;
	EXPECT_FLOAT_EQ(sum.x, 6.0f);
	EXPECT_FLOAT_EQ(sum.y, 8.0f);
	EXPECT_FLOAT_EQ(sum.z, 10.0f);
	EXPECT_FLOAT_EQ(sum.w, 12.0f);

	agmath::Quaternion diff = b - a;
	EXPECT_FLOAT_EQ(diff.x, 4.0f);
	EXPECT_FLOAT_EQ(diff.y, 4.0f);
	EXPECT_FLOAT_EQ(diff.z, 4.0f);
	EXPECT_FLOAT_EQ(diff.w, 4.0f);

	agmath::Quaternion neg = -a;
	EXPECT_FLOAT_EQ(neg.x, -1.0f);
	EXPECT_FLOAT_EQ(neg.y, -2.0f);
	EXPECT_FLOAT_EQ(neg.z, -3.0f);
	EXPECT_FLOAT_EQ(neg.w, -4.0f);

	agmath::Quaternion scaled = a * 2.0f;
	EXPECT_FLOAT_EQ(scaled.x, 2.0f);
	EXPECT_FLOAT_EQ(scaled.y, 4.0f);
	EXPECT_FLOAT_EQ(scaled.z, 6.0f);
	EXPECT_FLOAT_EQ(scaled.w, 8.0f);

	agmath::Quaternion scaledLeft = 2.0f * a;
	EXPECT_FLOAT_EQ(scaledLeft.x, 2.0f);
	EXPECT_FLOAT_EQ(scaledLeft.y, 4.0f);
	EXPECT_FLOAT_EQ(scaledLeft.z, 6.0f);
	EXPECT_FLOAT_EQ(scaledLeft.w, 8.0f);

	agmath::Quaternion divided = a / 2.0f;
	EXPECT_FLOAT_EQ(divided.x, 0.5f);
	EXPECT_FLOAT_EQ(divided.y, 1.0f);
	EXPECT_FLOAT_EQ(divided.z, 1.5f);
	EXPECT_FLOAT_EQ(divided.w, 2.0f);

	agmath::Quaternion c{ 1.0f, 2.0f, 3.0f, 4.0f };

	c += agmath::Quaternion{ 5.0f, 6.0f, 7.0f, 8.0f };
	EXPECT_FLOAT_EQ(c.x, 6.0f);
	EXPECT_FLOAT_EQ(c.y, 8.0f);
	EXPECT_FLOAT_EQ(c.z, 10.0f);
	EXPECT_FLOAT_EQ(c.w, 12.0f);

	c -= agmath::Quaternion{ 5.0f, 6.0f, 7.0f, 8.0f };
	EXPECT_FLOAT_EQ(c.x, 1.0f);
	EXPECT_FLOAT_EQ(c.y, 2.0f);
	EXPECT_FLOAT_EQ(c.z, 3.0f);
	EXPECT_FLOAT_EQ(c.w, 4.0f);

	c *= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 2.0f);
	EXPECT_FLOAT_EQ(c.y, 4.0f);
	EXPECT_FLOAT_EQ(c.z, 6.0f);
	EXPECT_FLOAT_EQ(c.w, 8.0f);

	c /= 2.0f;
	EXPECT_FLOAT_EQ(c.x, 1.0f);
	EXPECT_FLOAT_EQ(c.y, 2.0f);
	EXPECT_FLOAT_EQ(c.z, 3.0f);
	EXPECT_FLOAT_EQ(c.w, 4.0f);
}

TEST(Quaternion, Multiplication)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;

	agmath::Quaternion r1 = id * id;
	EXPECT_FLOAT_EQ(r1.x, 0.0f);
	EXPECT_FLOAT_EQ(r1.y, 0.0f);
	EXPECT_FLOAT_EQ(r1.z, 0.0f);
	EXPECT_FLOAT_EQ(r1.w, 1.0f);

	agmath::Quaternion q{ 0.1f, 0.2f, 0.3f, 0.9f };
	agmath::Quaternion r2 = id * q;
	EXPECT_FLOAT_EQ(r2.x, 0.1f);
	EXPECT_FLOAT_EQ(r2.y, 0.2f);
	EXPECT_FLOAT_EQ(r2.z, 0.3f);
	EXPECT_FLOAT_EQ(r2.w, 0.9f);

	agmath::Quaternion r3 = q * id;
	EXPECT_FLOAT_EQ(r3.x, 0.1f);
	EXPECT_FLOAT_EQ(r3.y, 0.2f);
	EXPECT_FLOAT_EQ(r3.z, 0.3f);
	EXPECT_FLOAT_EQ(r3.w, 0.9f);

	agmath::Quaternion qz = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);
	agmath::Quaternion qx = agmath::AngleAxis(90.0f, agmath::Vector3::Right);

	agmath::Quaternion zx = qz * qx;
	agmath::Quaternion xz = qx * qz;

	EXPECT_FALSE(zx.IsNearlyEqual(xz));
}

TEST(Quaternion, Length)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;
	EXPECT_FLOAT_EQ(id.Length(), 1.0f);
	EXPECT_FLOAT_EQ(id.LengthSquared(), 1.0f);
	EXPECT_TRUE(id.IsNormalized());

	agmath::Quaternion notUnit{ 1.0f, 2.0f, 3.0f, 4.0f };
	EXPECT_FLOAT_EQ(notUnit.LengthSquared(), 30.0f);
	EXPECT_FALSE(notUnit.IsNormalized());

	agmath::Quaternion n = notUnit.GetNormalized();
	EXPECT_NEAR(n.Length(), 1.0f, 1e-5f);
	EXPECT_TRUE(n.IsNormalized());

	notUnit.Normalize();
	EXPECT_NEAR(notUnit.Length(), 1.0f, 1e-5f);

	agmath::Quaternion zero;
	agmath::Quaternion zn = zero.GetNormalized();
	EXPECT_FLOAT_EQ(zn.w, 1.0f);
	EXPECT_FLOAT_EQ(zn.x, 0.0f);
	EXPECT_FLOAT_EQ(zn.y, 0.0f);
	EXPECT_FLOAT_EQ(zn.z, 0.0f);
}

TEST(Quaternion, Dot)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;
	agmath::Quaternion q{ 1.0f, 2.0f, 3.0f, 4.0f };

	EXPECT_FLOAT_EQ(agmath::Dot(id, id), 1.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(id, q), 4.0f);
	EXPECT_FLOAT_EQ(agmath::Dot(q, q), 30.0f);
}

TEST(Quaternion, Angle)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;

	EXPECT_FLOAT_EQ(agmath::Angle(id, id), 0.0f);

	agmath::Quaternion q90 = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);
	EXPECT_NEAR(agmath::Angle(id, q90), 90.0f, 1e-4f);

	agmath::Quaternion q180 = agmath::AngleAxis(180.0f, agmath::Vector3::Forward);
	EXPECT_NEAR(agmath::Angle(id, q180), 180.0f, 1e-4f);

	agmath::Quaternion q270 = agmath::AngleAxis(270.0f, agmath::Vector3::Forward);
	EXPECT_NEAR(agmath::Angle(id, q270), 90.0f, 1e-4f);

	EXPECT_NEAR(agmath::Angle(q90, -q90), 0.0f, 1e-4f);
}

TEST(Quaternion, AngleAxis)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;
	agmath::Vector3 zAxis = agmath::Vector3::Forward;

	agmath::Quaternion q0 = agmath::AngleAxis(0.0f, zAxis);
	EXPECT_TRUE(q0.IsSameRotation(id));

	agmath::Quaternion q90 = agmath::AngleAxis(90.0f, zAxis);
	EXPECT_NEAR(q90.x, 0.0f, 1e-5f);
	EXPECT_NEAR(q90.y, 0.0f, 1e-5f);
	EXPECT_NEAR(q90.z, 0.70710678f, 1e-5f);
	EXPECT_NEAR(q90.w, 0.70710678f, 1e-5f);

	agmath::Quaternion q90b = agmath::AngleAxis(90.0f, agmath::Vector3{ 0.0f, 0.0f, 5.0f });
	EXPECT_TRUE(q90.IsSameRotation(q90b));

	agmath::Quaternion qZero = agmath::AngleAxis(90.0f, agmath::Vector3::Zero);
	EXPECT_TRUE(qZero.IsSameRotation(id));

	float angle;
	agmath::Vector3 axis;
	q90.ToAngleAxis(angle, axis);
	EXPECT_NEAR(angle, 90.0f, 1e-3f);
	EXPECT_NEAR(axis.x, 0.0f, 1e-5f);
	EXPECT_NEAR(axis.y, 0.0f, 1e-5f);
	EXPECT_NEAR(axis.z, 1.0f, 1e-5f);

	agmath::Quaternion q270 = agmath::AngleAxis(270.0f, zAxis);
	q270.ToAngleAxis(angle, axis);
	EXPECT_NEAR(angle, 270.0f, 1e-3f);
	EXPECT_NEAR(axis.x, 0.0f, 1e-5f);
	EXPECT_NEAR(axis.y, 0.0f, 1e-5f);
	EXPECT_NEAR(axis.z, 1.0f, 1e-5f);

	agmath::Quaternion negId = -id;
	negId.ToAngleAxis(angle, axis);
	EXPECT_NEAR(angle, 360.0f, 1e-3f);
}

TEST(Quaternion, Euler)
{
	agmath::Quaternion q0 = agmath::Euler(0.0f, 0.0f, 0.0f);
	EXPECT_TRUE(q0.IsSameRotation(agmath::Quaternion::Identity));

	agmath::Quaternion qx = agmath::Euler(90.0f, 0.0f, 0.0f);
	agmath::Vector3 ex = qx.ToEulerAngles();
	EXPECT_NEAR(ex.x, 90.0f, 1e-3f);
	EXPECT_NEAR(ex.y, 0.0f, 1e-3f);
	EXPECT_NEAR(ex.z, 0.0f, 1e-3f);

	agmath::Quaternion qy = agmath::Euler(0.0f, 90.0f, 0.0f);
	agmath::Vector3 ey = qy.ToEulerAngles();
	EXPECT_NEAR(ey.x, 0.0f, 1e-3f);
	EXPECT_NEAR(ey.y, 90.0f, 1e-3f);
	EXPECT_NEAR(ey.z, 0.0f, 1e-3f);

	agmath::Quaternion qz = agmath::Euler(0.0f, 0.0f, 90.0f);
	agmath::Vector3 ez = qz.ToEulerAngles();
	EXPECT_NEAR(ez.x, 0.0f, 1e-3f);
	EXPECT_NEAR(ez.y, 0.0f, 1e-3f);
	EXPECT_NEAR(ez.z, 90.0f, 1e-3f);

	agmath::Quaternion q = agmath::Euler(30.0f, 60.0f, 45.0f);
	agmath::Vector3 e = q.ToEulerAngles();
	agmath::Quaternion q2 = agmath::Euler(e.x, e.y, e.z);
	EXPECT_TRUE(q.IsSameRotation(q2));

	agmath::Quaternion qLock = agmath::Euler(90.0f, 45.0f, 0.0f);
	agmath::Vector3 eLock = qLock.ToEulerAngles();
	agmath::Quaternion qLock2 = agmath::Euler(eLock.x, eLock.y, eLock.z);
	EXPECT_TRUE(qLock.IsSameRotation(qLock2));

	EXPECT_NEAR(eLock.x, 90.0f, 1e-3f);
	EXPECT_NEAR(eLock.y, 45.0f, 1e-3f);
	EXPECT_NEAR(eLock.z, 0.0f, 1e-3f);
}

TEST(Quaternion, FromToRotation)
{
	agmath::Quaternion qSame = agmath::FromToRotation(agmath::Vector3::Right, agmath::Vector3::Right);
	EXPECT_TRUE(qSame.IsSameRotation(agmath::Quaternion::Identity));

	agmath::Quaternion qXY = agmath::FromToRotation(agmath::Vector3::Right, agmath::Vector3::Up);
	agmath::Vector3 rXY = qXY * agmath::Vector3::Right;
	EXPECT_NEAR(rXY.x, 0.0f, 1e-4f);
	EXPECT_NEAR(rXY.y, 1.0f, 1e-4f);
	EXPECT_NEAR(rXY.z, 0.0f, 1e-4f);

	agmath::Quaternion qAnti = agmath::FromToRotation(agmath::Vector3::Right, agmath::Vector3::Left);
	agmath::Vector3 rAnti = qAnti * agmath::Vector3::Right;
	EXPECT_NEAR(rAnti.x, -1.0f, 1e-4f);
	EXPECT_NEAR(rAnti.y, 0.0f, 1e-4f);
	EXPECT_NEAR(rAnti.z, 0.0f, 1e-4f);

	agmath::Quaternion qZero = agmath::FromToRotation(agmath::Vector3::Zero, agmath::Vector3::Up);
	EXPECT_TRUE(qZero.IsSameRotation(agmath::Quaternion::Identity));
}

TEST(Quaternion, LookRotation)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;

	agmath::Quaternion qId = agmath::LookRotation(agmath::Vector3::Forward, agmath::Vector3::Up);
	EXPECT_TRUE(qId.IsSameRotation(id));

	agmath::Quaternion qRight = agmath::LookRotation(agmath::Vector3::Right, agmath::Vector3::Up);
	agmath::Vector3 rotated = qRight * agmath::Vector3::Forward;
	EXPECT_NEAR(rotated.x, 1.0f, 1e-4f);
	EXPECT_NEAR(rotated.y, 0.0f, 1e-4f);
	EXPECT_NEAR(rotated.z, 0.0f, 1e-4f);

	agmath::Quaternion qZero = agmath::LookRotation(agmath::Vector3::Zero, agmath::Vector3::Up);
	EXPECT_TRUE(qZero.IsSameRotation(id));

	agmath::Quaternion qParallel = agmath::LookRotation(agmath::Vector3::Forward, agmath::Vector3::Forward);
	EXPECT_TRUE(qParallel.IsSameRotation(id));
}

TEST(Quaternion, Rotation)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;

	agmath::Vector3 v1 = id * agmath::Vector3{ 1.0f, 2.0f, 3.0f };
	EXPECT_FLOAT_EQ(v1.x, 1.0f);
	EXPECT_FLOAT_EQ(v1.y, 2.0f);
	EXPECT_FLOAT_EQ(v1.z, 3.0f);

	agmath::Quaternion qZ = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);
	agmath::Vector3 vZ = qZ * agmath::Vector3::Right;
	EXPECT_NEAR(vZ.x, 0.0f, 1e-5f);
	EXPECT_NEAR(vZ.y, 1.0f, 1e-5f);
	EXPECT_NEAR(vZ.z, 0.0f, 1e-5f);

	agmath::Quaternion qX = agmath::AngleAxis(90.0f, agmath::Vector3::Right);
	agmath::Vector3 vX = qX * agmath::Vector3::Up;
	EXPECT_NEAR(vX.x, 0.0f, 1e-5f);
	EXPECT_NEAR(vX.y, 0.0f, 1e-5f);
	EXPECT_NEAR(vX.z, 1.0f, 1e-5f);

	agmath::Quaternion qY = agmath::AngleAxis(90.0f, agmath::Vector3::Up);
	agmath::Vector3 vY = qY * agmath::Vector3::Forward;
	EXPECT_NEAR(vY.x, 1.0f, 1e-5f);
	EXPECT_NEAR(vY.y, 0.0f, 1e-5f);
	EXPECT_NEAR(vY.z, 0.0f, 1e-5f);
}

TEST(Quaternion, Inverse)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;

	agmath::Quaternion invId = agmath::Inverse(id);
	EXPECT_TRUE(invId.IsSameRotation(id));

	agmath::Quaternion q = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);
	agmath::Quaternion invQ = agmath::Inverse(q);

	agmath::Quaternion product = q * invQ;
	EXPECT_TRUE(product.IsSameRotation(id));

	agmath::Quaternion product2 = invQ * q;
	EXPECT_TRUE(product2.IsSameRotation(id));

	agmath::Quaternion zero;
	agmath::Quaternion invZero = agmath::Inverse(zero);
	EXPECT_TRUE(invZero.IsSameRotation(id));
}

TEST(Quaternion, Interpolation)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;
	agmath::Quaternion q90 = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);
	agmath::Quaternion expectedMid = agmath::AngleAxis(45.0f, agmath::Vector3::Forward);

	agmath::Quaternion mid = agmath::Lerp(id, q90, 0.5f);
	EXPECT_TRUE(mid.IsSameRotation(expectedMid));

	EXPECT_TRUE(agmath::Lerp(id, q90, -0.5f).IsSameRotation(id));
	EXPECT_TRUE(agmath::Lerp(id, q90, 1.5f).IsSameRotation(q90));

	agmath::Quaternion sMid = agmath::Slerp(id, q90, 0.5f);
	EXPECT_TRUE(sMid.IsSameRotation(expectedMid));

	EXPECT_TRUE(agmath::Slerp(id, q90, -0.5f).IsSameRotation(id));
	EXPECT_TRUE(agmath::Slerp(id, q90, 1.5f).IsSameRotation(q90));

	agmath::Quaternion q270 = agmath::AngleAxis(270.0f, agmath::Vector3::Forward);
	agmath::Quaternion sShort = agmath::Slerp(id, q270, 0.5f);
	agmath::Quaternion expectedShort = agmath::AngleAxis(-45.0f, agmath::Vector3::Forward);
	EXPECT_TRUE(sShort.IsSameRotation(expectedShort));
}

TEST(Quaternion, Movement)
{
	agmath::Quaternion id = agmath::Quaternion::Identity;
	agmath::Quaternion q90 = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);

	EXPECT_TRUE(agmath::RotateTowards(id, q90, 0.0f).IsSameRotation(id));

	agmath::Quaternion halfway = agmath::RotateTowards(id, q90, 45.0f);
	agmath::Quaternion expected = agmath::AngleAxis(45.0f, agmath::Vector3::Forward);
	EXPECT_TRUE(halfway.IsSameRotation(expected));

	EXPECT_TRUE(agmath::RotateTowards(id, q90, 90.0f).IsSameRotation(q90));
	EXPECT_TRUE(agmath::RotateTowards(id, q90, 1000.0f).IsSameRotation(q90));
}
