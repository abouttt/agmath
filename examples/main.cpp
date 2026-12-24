#include <iostream>
#include <agmath/vector2int.h>

int main()
{
	agmath::Vector2Int a{ 3, 4 };
	agmath::Vector2Int b{ 1, 2 };
	agmath::Vector2Int zero;
	std::cout << "a = (" << a.x << ", " << a.y << ")\n";
	std::cout << "zero = (" << zero.x << ", " << zero.y << ")\n";

	agmath::Vector2Int up = agmath::Vector2Int::Up;
	std::cout << "Up = (" << up.x << ", " << up.y << ")\n";
	std::cout << "Right = (" << agmath::Vector2Int::Right.x << ", " << agmath::Vector2Int::Right.y << ")\n";

	agmath::Vector2Int sum = a + b;
	std::cout << "a + b = (" << sum.x << ", " << sum.y << ")\n";

	agmath::Vector2Int scaled = a * 2;
	std::cout << "a * 2 = (" << scaled.x << ", " << scaled.y << ")\n";

	agmath::Vector2Int neg = -a;
	std::cout << "-a = (" << neg.x << ", " << neg.y << ")\n";

	std::cout << "Length(a) = " << a.Length() << '\n';
	std::cout << "LengthSquared(a) = " << a.LengthSquared() << '\n';

	agmath::Vector2Int absV = agmath::Vector2Int{ -3, -4 }.GetAbs();
	std::cout << "GetAbs(-3,-4) = (" << absV.x << ", " << absV.y << ")\n";

	std::cout << "Dot(a, b) = " << agmath::Dot(a, b) << '\n';
	std::cout << "Cross(a, b) = " << agmath::Cross(a, b) << '\n';

	std::cout << "Distance(a, b) = " << agmath::Distance(a, b) << '\n';

	agmath::Vector2Int perp = agmath::Perpendicular(a);
	std::cout << "Perpendicular(a) = (" << perp.x << ", " << perp.y << ")\n";

	agmath::Vector2Int minV = agmath::Min(agmath::Vector2Int{ 1, 5 }, agmath::Vector2Int{ 3, 2 });
	std::cout << "Min = (" << minV.x << ", " << minV.y << ")\n";

	agmath::Vector2Int maxV = agmath::Max(agmath::Vector2Int{ 1, 5 }, agmath::Vector2Int{ 3, 2 });
	std::cout << "Max = (" << maxV.x << ", " << maxV.y << ")\n";

	agmath::Vector2Int clamped = agmath::Clamp(agmath::Vector2Int{ 5, -1 }, agmath::Vector2Int{ 0, 0 }, agmath::Vector2Int{ 3, 3 });
	std::cout << "Clamp = (" << clamped.x << ", " << clamped.y << ")\n";

	agmath::Vector2Int s;
	s.Set(7, 8);
	std::cout << "Set(7, 8) = (" << s.x << ", " << s.y << ")\n";

	return 0;
}
