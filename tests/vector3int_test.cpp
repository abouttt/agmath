#include <gtest/gtest.h>
#include <agmath/vector3int.h>

TEST(Vector3Int, Construction)
{
	agmath::Vector3Int zero;
	EXPECT_EQ(zero.x, 0);
	EXPECT_EQ(zero.y, 0);
	EXPECT_EQ(zero.z, 0);

	agmath::Vector3Int v{ 3, 4, 5 };
	EXPECT_EQ(v.x, 3);
	EXPECT_EQ(v.y, 4);
	EXPECT_EQ(v.z, 5);

	EXPECT_EQ(agmath::Vector3Int::Zero, (agmath::Vector3Int{ 0, 0, 0 }));
	EXPECT_EQ(agmath::Vector3Int::One, (agmath::Vector3Int{ 1, 1, 1 }));
	EXPECT_EQ(agmath::Vector3Int::Up, (agmath::Vector3Int{ 0, 1, 0 }));
	EXPECT_EQ(agmath::Vector3Int::Down, (agmath::Vector3Int{ 0, -1, 0 }));
	EXPECT_EQ(agmath::Vector3Int::Left, (agmath::Vector3Int{ -1, 0, 0 }));
	EXPECT_EQ(agmath::Vector3Int::Right, (agmath::Vector3Int{ 1, 0, 0 }));
	EXPECT_EQ(agmath::Vector3Int::Forward, (agmath::Vector3Int{ 0, 0, 1 }));
	EXPECT_EQ(agmath::Vector3Int::Back, (agmath::Vector3Int{ 0, 0, -1 }));

	constexpr agmath::Vector3Int c{ 1, 2, 3 };
	static_assert(c.x == 1 && c.y == 2 && c.z == 3, "Vector3Int should be constexpr-constructible");
}

TEST(Vector3Int, Operators)
{
	agmath::Vector3Int a{ 1, 2, 3 };
	agmath::Vector3Int b{ 4, 5, 6 };

	EXPECT_EQ(a[0], 1);
	EXPECT_EQ(a[1], 2);
	EXPECT_EQ(a[2], 3);

	agmath::Vector3Int v{ 1, 2, 3 };
	v[0] = 10;
	EXPECT_EQ(v.x, 10);
	EXPECT_EQ(v.y, 2);
	EXPECT_EQ(v.z, 3);

	v[1] = 20;
	EXPECT_EQ(v.x, 10);
	EXPECT_EQ(v.y, 20);
	EXPECT_EQ(v.z, 3);

	v[2] = 30;
	EXPECT_EQ(v.x, 10);
	EXPECT_EQ(v.y, 20);
	EXPECT_EQ(v.z, 30);

	const agmath::Vector3Int cv{ 5, 6, 7 };
	EXPECT_EQ(cv[0], 5);
	EXPECT_EQ(cv[1], 6);
	EXPECT_EQ(cv[2], 7);

	EXPECT_THROW(a[3], std::out_of_range);
	EXPECT_THROW(a[-1], std::out_of_range);

	agmath::Vector3Int sum = a + b;
	EXPECT_EQ(sum.x, 5);
	EXPECT_EQ(sum.y, 7);
	EXPECT_EQ(sum.z, 9);

	agmath::Vector3Int diff = b - a;
	EXPECT_EQ(diff.x, 3);
	EXPECT_EQ(diff.y, 3);
	EXPECT_EQ(diff.z, 3);

	agmath::Vector3Int neg = -a;
	EXPECT_EQ(neg.x, -1);
	EXPECT_EQ(neg.y, -2);
	EXPECT_EQ(neg.z, -3);

	agmath::Vector3Int scaled = a * 2;
	EXPECT_EQ(scaled.x, 2);
	EXPECT_EQ(scaled.y, 4);
	EXPECT_EQ(scaled.z, 6);

	agmath::Vector3Int scaledLeft = 2 * a;
	EXPECT_EQ(scaledLeft.x, 2);
	EXPECT_EQ(scaledLeft.y, 4);
	EXPECT_EQ(scaledLeft.z, 6);

	agmath::Vector3Int divided = b / 2;
	EXPECT_EQ(divided.x, 2);
	EXPECT_EQ(divided.y, 2);
	EXPECT_EQ(divided.z, 3);

	agmath::Vector3Int componentMul = a * b;
	EXPECT_EQ(componentMul.x, 4);
	EXPECT_EQ(componentMul.y, 10);
	EXPECT_EQ(componentMul.z, 18);

	agmath::Vector3Int componentDiv = b / a;
	EXPECT_EQ(componentDiv.x, 4);
	EXPECT_EQ(componentDiv.y, 2);
	EXPECT_EQ(componentDiv.z, 2);

	agmath::Vector3Int c{ 1, 2, 3 };

	c += agmath::Vector3Int{ 4, 5, 6 };
	EXPECT_EQ(c.x, 5);
	EXPECT_EQ(c.y, 7);
	EXPECT_EQ(c.z, 9);

	c -= agmath::Vector3Int{ 1, 2, 3 };
	EXPECT_EQ(c.x, 4);
	EXPECT_EQ(c.y, 5);
	EXPECT_EQ(c.z, 6);

	c *= 2;
	EXPECT_EQ(c.x, 8);
	EXPECT_EQ(c.y, 10);
	EXPECT_EQ(c.z, 12);

	c /= 2;
	EXPECT_EQ(c.x, 4);
	EXPECT_EQ(c.y, 5);
	EXPECT_EQ(c.z, 6);

	c *= agmath::Vector3Int{ 2, 3, 4 };
	EXPECT_EQ(c.x, 8);
	EXPECT_EQ(c.y, 15);
	EXPECT_EQ(c.z, 24);

	c /= agmath::Vector3Int{ 2, 5, 6 };
	EXPECT_EQ(c.x, 4);
	EXPECT_EQ(c.y, 3);
	EXPECT_EQ(c.z, 4);

	agmath::Vector3Int d{ 1, 2, 3 };
	agmath::Vector3Int e{ 1, 2, 3 };
	agmath::Vector3Int f{ 1, 2, 4 };

	EXPECT_TRUE(d == e);
	EXPECT_FALSE(d == f);
	EXPECT_TRUE(d != f);
	EXPECT_FALSE(d != e);
}

TEST(Vector3Int, Length)
{
	agmath::Vector3Int v{ 2, 3, 6 };
	agmath::Vector3Int zero;
	agmath::Vector3Int xUnit{ 1, 0, 0 };
	agmath::Vector3Int yUnit{ 0, 1, 0 };
	agmath::Vector3Int zUnit{ 0, 0, 1 };
	agmath::Vector3Int big{ 100000, 0, 0 };

	EXPECT_FLOAT_EQ(v.Length(), 7.0f);
	EXPECT_EQ(v.LengthSquared(), 49);
	EXPECT_FLOAT_EQ(zero.Length(), 0.0f);
	EXPECT_FLOAT_EQ(xUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(yUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(zUnit.Length(), 1.0f);

	EXPECT_FLOAT_EQ(big.Length(), 100000.0f);
}

TEST(Vector3Int, ComponentWise)
{
	agmath::Vector3Int a{ -1, 2, -3 };
	agmath::Vector3Int v{ 3, 5, 7 };

	agmath::Vector3Int absV = a.GetAbs();
	EXPECT_EQ(absV.x, 1);
	EXPECT_EQ(absV.y, 2);
	EXPECT_EQ(absV.z, 3);

	EXPECT_EQ(v.GetMin(), 3);
	EXPECT_EQ(v.GetMax(), 7);

	agmath::Vector3Int x{ 1, 5, 3 };
	agmath::Vector3Int y{ 3, 2, 6 };

	agmath::Vector3Int minV = agmath::Min(x, y);
	EXPECT_EQ(minV.x, 1);
	EXPECT_EQ(minV.y, 2);
	EXPECT_EQ(minV.z, 3);

	agmath::Vector3Int maxV = agmath::Max(x, y);
	EXPECT_EQ(maxV.x, 3);
	EXPECT_EQ(maxV.y, 5);
	EXPECT_EQ(maxV.z, 6);

	agmath::Vector3Int clamped = agmath::Clamp(
		agmath::Vector3Int{ 5, -1, 2 },
		agmath::Vector3Int{ 0, 0, 0 },
		agmath::Vector3Int{ 3, 3, 3 });
	EXPECT_EQ(clamped.x, 3);
	EXPECT_EQ(clamped.y, 0);
	EXPECT_EQ(clamped.z, 2);

	agmath::Vector3Int set;
	set.Set(3, 4, 5);
	EXPECT_EQ(set.x, 3);
	EXPECT_EQ(set.y, 4);
	EXPECT_EQ(set.z, 5);
}

TEST(Vector3Int, DotCross)
{
	agmath::Vector3Int a{ 1, 2, 3 };
	agmath::Vector3Int b{ 4, 5, 6 };
	agmath::Vector3Int xAxis{ 1, 0, 0 };
	agmath::Vector3Int yAxis{ 0, 1, 0 };
	agmath::Vector3Int zAxis{ 0, 0, 1 };

	EXPECT_EQ(agmath::Dot(a, b), 32);
	EXPECT_EQ(agmath::Dot(a, a), 14);
	EXPECT_EQ(agmath::Dot(xAxis, yAxis), 0);
	EXPECT_EQ(agmath::Dot(xAxis, xAxis), 1);

	agmath::Vector3Int xy = agmath::Cross(xAxis, yAxis);
	EXPECT_EQ(xy.x, 0);
	EXPECT_EQ(xy.y, 0);
	EXPECT_EQ(xy.z, 1);

	agmath::Vector3Int yz = agmath::Cross(yAxis, zAxis);
	EXPECT_EQ(yz.x, 1);
	EXPECT_EQ(yz.y, 0);
	EXPECT_EQ(yz.z, 0);

	agmath::Vector3Int zx = agmath::Cross(zAxis, xAxis);
	EXPECT_EQ(zx.x, 0);
	EXPECT_EQ(zx.y, 1);
	EXPECT_EQ(zx.z, 0);

	agmath::Vector3Int yx = agmath::Cross(yAxis, xAxis);
	EXPECT_EQ(yx.x, 0);
	EXPECT_EQ(yx.y, 0);
	EXPECT_EQ(yx.z, -1);

	agmath::Vector3Int self = agmath::Cross(a, a);
	EXPECT_EQ(self.x, 0);
	EXPECT_EQ(self.y, 0);
	EXPECT_EQ(self.z, 0);
}

TEST(Vector3Int, Distance)
{
	agmath::Vector3Int origin;
	agmath::Vector3Int v{ 2, 3, 6 };
	agmath::Vector3Int same{ 1, 1, 1 };

	EXPECT_FLOAT_EQ(agmath::Distance(origin, v), 7.0f);
	EXPECT_EQ(agmath::DistanceSquared(origin, v), 49);
	EXPECT_FLOAT_EQ(agmath::Distance(same, same), 0.0f);
}
