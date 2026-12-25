#include <gtest/gtest.h>
#include <agmath/vector2int.h>

TEST(Vector2Int, Construction)
{
	agmath::Vector2Int zero;
	EXPECT_EQ(zero.x, 0);
	EXPECT_EQ(zero.y, 0);

	agmath::Vector2Int v{ 3, 4 };
	EXPECT_EQ(v.x, 3);
	EXPECT_EQ(v.y, 4);

	EXPECT_EQ(agmath::Vector2Int::Zero, (agmath::Vector2Int{ 0, 0 }));
	EXPECT_EQ(agmath::Vector2Int::One, (agmath::Vector2Int{ 1, 1 }));
	EXPECT_EQ(agmath::Vector2Int::Up, (agmath::Vector2Int{ 0, 1 }));
	EXPECT_EQ(agmath::Vector2Int::Down, (agmath::Vector2Int{ 0, -1 }));
	EXPECT_EQ(agmath::Vector2Int::Left, (agmath::Vector2Int{ -1, 0 }));
	EXPECT_EQ(agmath::Vector2Int::Right, (agmath::Vector2Int{ 1, 0 }));

	constexpr agmath::Vector2Int c{ 1, 2 };
	static_assert(c.x == 1 && c.y == 2, "Vector2Int should be constexpr-constructible");
}

TEST(Vector2Int, Operators)
{
	agmath::Vector2Int a{ 1, 2 };
	agmath::Vector2Int b{ 3, 4 };

	EXPECT_EQ(a[0], 1);
	EXPECT_EQ(a[1], 2);

	agmath::Vector2Int v{ 3, 4 };
	v[0] = 10;
	EXPECT_EQ(v.x, 10);

	const agmath::Vector2Int cv{ 5, 6 };
	EXPECT_EQ(cv[0], 5);
	EXPECT_EQ(cv[1], 6);

	EXPECT_THROW(a[2], std::out_of_range);
	EXPECT_THROW(a[-1], std::out_of_range);

	agmath::Vector2Int sum = a + b;
	EXPECT_EQ(sum.x, 4);
	EXPECT_EQ(sum.y, 6);

	agmath::Vector2Int diff = b - a;
	EXPECT_EQ(diff.x, 2);
	EXPECT_EQ(diff.y, 2);

	agmath::Vector2Int neg = -a;
	EXPECT_EQ(neg.x, -1);
	EXPECT_EQ(neg.y, -2);

	agmath::Vector2Int scaled = a * 2;
	EXPECT_EQ(scaled.x, 2);
	EXPECT_EQ(scaled.y, 4);

	agmath::Vector2Int scaledLeft = 2 * a;
	EXPECT_EQ(scaledLeft.x, 2);
	EXPECT_EQ(scaledLeft.y, 4);

	agmath::Vector2Int divided = b / 2;
	EXPECT_EQ(divided.x, 1);
	EXPECT_EQ(divided.y, 2);

	agmath::Vector2Int componentMul = a * b;
	EXPECT_EQ(componentMul.x, 3);
	EXPECT_EQ(componentMul.y, 8);

	agmath::Vector2Int componentDiv = b / a;
	EXPECT_EQ(componentDiv.x, 3);
	EXPECT_EQ(componentDiv.y, 2);

	agmath::Vector2Int c{ 1, 2 };

	c += agmath::Vector2Int{ 3, 4 };
	EXPECT_EQ(c.x, 4);
	EXPECT_EQ(c.y, 6);

	c -= agmath::Vector2Int{ 1, 2 };
	EXPECT_EQ(c.x, 3);
	EXPECT_EQ(c.y, 4);

	c *= 2;
	EXPECT_EQ(c.x, 6);
	EXPECT_EQ(c.y, 8);

	c /= 2;
	EXPECT_EQ(c.x, 3);
	EXPECT_EQ(c.y, 4);

	c *= agmath::Vector2Int{ 2, 3 };
	EXPECT_EQ(c.x, 6);
	EXPECT_EQ(c.y, 12);

	c /= agmath::Vector2Int{ 3, 4 };
	EXPECT_EQ(c.x, 2);
	EXPECT_EQ(c.y, 3);

	agmath::Vector2Int d{ 1, 2 };
	agmath::Vector2Int e{ 1, 2 };
	agmath::Vector2Int f{ 1, 3 };

	EXPECT_TRUE(d == e);
	EXPECT_FALSE(d == f);
	EXPECT_TRUE(d != f);
	EXPECT_FALSE(d != e);
}

TEST(Vector2Int, Length)
{
	agmath::Vector2Int v{ 3, 4 };
	agmath::Vector2Int zero;
	agmath::Vector2Int xUnit{ 1, 0 };
	agmath::Vector2Int yUnit{ 0, 1 };
	agmath::Vector2Int big{ 100000, 0 };

	EXPECT_FLOAT_EQ(v.Length(), 5.0f);
	EXPECT_EQ(v.LengthSquared(), 25);
	EXPECT_FLOAT_EQ(zero.Length(), 0.0f);
	EXPECT_FLOAT_EQ(xUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(yUnit.Length(), 1.0f);
	EXPECT_FLOAT_EQ(big.Length(), 100000.0f);
}

TEST(Vector2Int, ComponentWise)
{
	agmath::Vector2Int a{ -3, 4 };
	agmath::Vector2Int v{ 3, 5 };

	agmath::Vector2Int absV = a.GetAbs();
	EXPECT_EQ(absV.x, 3);
	EXPECT_EQ(absV.y, 4);

	EXPECT_EQ(v.GetMin(), 3);
	EXPECT_EQ(v.GetMax(), 5);

	agmath::Vector2Int x{ 1, 5 };
	agmath::Vector2Int y{ 3, 2 };

	agmath::Vector2Int minV = agmath::Min(x, y);
	EXPECT_EQ(minV.x, 1);
	EXPECT_EQ(minV.y, 2);

	agmath::Vector2Int maxV = agmath::Max(x, y);
	EXPECT_EQ(maxV.x, 3);
	EXPECT_EQ(maxV.y, 5);

	agmath::Vector2Int clamped = agmath::Clamp(
		agmath::Vector2Int{ 5, -1 },
		agmath::Vector2Int{ 0, 0 },
		agmath::Vector2Int{ 3, 3 });
	EXPECT_EQ(clamped.x, 3);
	EXPECT_EQ(clamped.y, 0);

	agmath::Vector2Int set;
	set.Set(3, 4);
	EXPECT_EQ(set.x, 3);
	EXPECT_EQ(set.y, 4);
}

TEST(Vector2Int, DotCross)
{
	agmath::Vector2Int a{ 1, 2 };
	agmath::Vector2Int b{ 3, 4 };
	agmath::Vector2Int xUnit{ 1, 0 };
	agmath::Vector2Int yUnit{ 0, 1 };

	EXPECT_EQ(agmath::Dot(a, b), 11);
	EXPECT_EQ(agmath::Dot(a, a), 5);
	EXPECT_EQ(agmath::Dot(xUnit, yUnit), 0);

	EXPECT_EQ(agmath::Cross(a, b), -2);
	EXPECT_EQ(agmath::Cross(a, a), 0);
	EXPECT_EQ(agmath::Cross(xUnit, yUnit), 1);
}

TEST(Vector2Int, Distance)
{
	agmath::Vector2Int origin;
	agmath::Vector2Int v{ 3, 4 };
	agmath::Vector2Int same{ 1, 1 };

	EXPECT_FLOAT_EQ(agmath::Distance(origin, v), 5.0f);
	EXPECT_EQ(agmath::DistanceSquared(origin, v), 25);
	EXPECT_FLOAT_EQ(agmath::Distance(same, same), 0.0f);
}

TEST(Vector2Int, Geometry)
{
	agmath::Vector2Int v{ 3, 4 };
	agmath::Vector2Int xUnit{ 1, 0 };

	agmath::Vector2Int perp = agmath::Perpendicular(v);
	EXPECT_EQ(perp.x, -4);
	EXPECT_EQ(perp.y, 3);

	agmath::Vector2Int perpX = agmath::Perpendicular(xUnit);
	EXPECT_EQ(perpX.x, 0);
	EXPECT_EQ(perpX.y, 1);
}
