#include <iostream>
#include <agmath/vector3int.h>

int main()
{
	agmath::Vector3Int a{ 1, 2, 3 };
	agmath::Vector3Int b{ 4, 5, 6 };
	agmath::Vector3Int zero;
	std::cout << "a = (" << a.x << ", " << a.y << ", " << a.z << ")\n";
	std::cout << "zero = (" << zero.x << ", " << zero.y << ", " << zero.z << ")\n";

	agmath::Vector3Int up = agmath::Vector3Int::Up;
	agmath::Vector3Int fwd = agmath::Vector3Int::Forward;
	std::cout << "Up = (" << up.x << ", " << up.y << ", " << up.z << ")\n";
	std::cout << "Forward = (" << fwd.x << ", " << fwd.y << ", " << fwd.z << ")\n";

	agmath::Vector3Int sum = a + b;
	std::cout << "a + b = (" << sum.x << ", " << sum.y << ", " << sum.z << ")\n";

	agmath::Vector3Int scaled = a * 2;
	std::cout << "a * 2 = (" << scaled.x << ", " << scaled.y << ", " << scaled.z << ")\n";

	agmath::Vector3Int neg = -a;
	std::cout << "-a = (" << neg.x << ", " << neg.y << ", " << neg.z << ")\n";

	agmath::Vector3Int v{ 1, 2, 3 };
	v[1] = 20;
	std::cout << "v[1]=20 : v = (" << v.x << ", " << v.y << ", " << v.z << ")\n";

	agmath::Vector3Int lattice{ 2, 3, 6 };
	std::cout << "Length(2,3,6) = " << lattice.Length() << '\n';
	std::cout << "LengthSquared(2,3,6) = " << lattice.LengthSquared() << '\n';

	agmath::Vector3Int absV = agmath::Vector3Int{ -1, -2, -3 }.GetAbs();
	std::cout << "GetAbs(-1,-2,-3) = (" << absV.x << ", " << absV.y << ", " << absV.z << ")\n";

	std::cout << "Dot(a, b) = " << agmath::Dot(a, b) << '\n';

	agmath::Vector3Int xAxis{ 1, 0, 0 };
	agmath::Vector3Int yAxis{ 0, 1, 0 };
	agmath::Vector3Int cross = agmath::Cross(xAxis, yAxis);
	std::cout << "Cross(X, Y) = (" << cross.x << ", " << cross.y << ", " << cross.z << ")\n";

	std::cout << "Distance(a, b) = " << agmath::Distance(a, b) << '\n';

	agmath::Vector3Int x{ 1, 5, 3 };
	agmath::Vector3Int y{ 3, 2, 6 };

	agmath::Vector3Int minV = agmath::Min(x, y);
	std::cout << "Min = (" << minV.x << ", " << minV.y << ", " << minV.z << ")\n";

	agmath::Vector3Int maxV = agmath::Max(x, y);
	std::cout << "Max = (" << maxV.x << ", " << maxV.y << ", " << maxV.z << ")\n";

	agmath::Vector3Int clamped = agmath::Clamp(
		agmath::Vector3Int{ 5, -1, 2 },
		agmath::Vector3Int{ 0, 0, 0 },
		agmath::Vector3Int{ 3, 3, 3 });
	std::cout << "Clamp = (" << clamped.x << ", " << clamped.y << ", " << clamped.z << ")\n";

	agmath::Vector3Int s;
	s.Set(7, 8, 9);
	std::cout << "Set(7, 8, 9) = (" << s.x << ", " << s.y << ", " << s.z << ")\n";

	agmath::Vector3Int chunk{ 2, 0, 4 };
	agmath::Vector3Int neighbor = chunk + agmath::Vector3Int::Forward;
	std::cout << "chunk + Forward = (" << neighbor.x << ", " << neighbor.y << ", " << neighbor.z << ")\n";

	return 0;
}
