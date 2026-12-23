#include <iostream>
#include <agmath/vector2.h>

int main()
{
	agmath::Vector2 a{ 3.0f, 4.0f };
	agmath::Vector2 b{ 1.0f, 2.0f };
	std::cout << "a = (" << a.x << ", " << a.y << ")\n";

	agmath::Vector2 sum = a + b;
	std::cout << "a + b = (" << sum.x << ", " << sum.y << ")\n";
	std::cout << "a * 2 = (" << (a * 2.0f).x << ", " << (a * 2.0f).y << ")\n";
	std::cout << "-a = (" << (-a).x << ", " << (-a).y << ")\n";

	std::cout << "Length(a) = " << a.Length() << '\n';
	std::cout << "LengthSquared = " << a.LengthSquared() << '\n';

	agmath::Vector2 n = a.GetNormalized();
	std::cout << "Normalized(a) = (" << n.x << ", " << n.y << ")\n";
	std::cout << "IsNormalized = " << n.IsNormalized() << '\n';

	std::cout << "a == a = " << (a == a) << '\n';
	std::cout << "IsNearlyEqual = " << a.IsNearlyEqual(a) << '\n';
	std::cout << "IsNearlyZero = " << a.IsNearlyZero() << '\n';

	agmath::Vector2 absV = agmath::Vector2{ -3.0f, -4.0f }.GetAbs();
	std::cout << "GetAbs(-3,-4) = (" << absV.x << ", " << absV.y << ")\n";

	std::cout << "Dot(a, b) = " << agmath::Dot(a, b) << '\n';
	std::cout << "Cross(a, b) = " << agmath::Cross(a, b) << '\n';

	std::cout << "Distance(a, b) = " << agmath::Distance(a, b) << '\n';

	agmath::Vector2 xAxis{ 1.0f, 0.0f };
	agmath::Vector2 yAxis{ 0.0f, 1.0f };
	std::cout << "Angle(x, y) = " << agmath::Angle(xAxis, yAxis) << '\n';
	std::cout << "SignedAngle(x, y) = " << agmath::SignedAngle(xAxis, yAxis) << '\n';

	agmath::Vector2 perp = agmath::Perpendicular(a);
	std::cout << "Perpendicular(a) = (" << perp.x << ", " << perp.y << ")\n";

	agmath::Vector2 dir{ 1.0f, -1.0f };
	agmath::Vector2 normal{ 0.0f, 1.0f };
	agmath::Vector2 reflected = agmath::Reflect(dir, normal);
	std::cout << "Reflect((1,-1),(0,1)) = (" << reflected.x << ", " << reflected.y << ")\n";

	agmath::Vector2 projected = agmath::Project(a, xAxis);
	std::cout << "Project(a, xAxis) = (" << projected.x << ", " << projected.y << ")\n";

	agmath::Vector2 lerped = agmath::Lerp(a, b, 0.5f);
	std::cout << "Lerp(a, b, 0.5) = (" << lerped.x << ", " << lerped.y << ")\n";

	agmath::Vector2 moved = agmath::MoveTowards(a, b, 1.0f);
	std::cout << "MoveTowards(a, b, 1) = (" << moved.x << ", " << moved.y << ")\n";

	agmath::Vector2 clamped = agmath::ClampLength(a, 2.0f);
	std::cout << "ClampLength(a, 2) = (" << clamped.x << ", " << clamped.y << ")\n";

	return 0;
}
