#include <iostream>
#include <agmath/vector4.h>

int main()
{
	agmath::Vector4 a{ 1.0f, 2.0f, 3.0f, 4.0f };
	agmath::Vector4 b{ 5.0f, 6.0f, 7.0f, 8.0f };
	agmath::Vector4 zero;
	std::cout << "a = (" << a.x << ", " << a.y << ", " << a.z << ", " << a.w << ")\n";
	std::cout << "zero = (" << zero.x << ", " << zero.y << ", " << zero.z << ", " << zero.w << ")\n";

	std::cout << "Zero = (" << agmath::Vector4::Zero.x << ", "
		<< agmath::Vector4::Zero.y << ", "
		<< agmath::Vector4::Zero.z << ", "
		<< agmath::Vector4::Zero.w << ")\n";
	std::cout << "One = (" << agmath::Vector4::One.x << ", "
		<< agmath::Vector4::One.y << ", "
		<< agmath::Vector4::One.z << ", "
		<< agmath::Vector4::One.w << ")\n";

	agmath::Vector4 sum = a + b;
	std::cout << "a + b = (" << sum.x << ", " << sum.y << ", " << sum.z << ", " << sum.w << ")\n";

	agmath::Vector4 scaled = a * 2.0f;
	std::cout << "a * 2 = (" << scaled.x << ", " << scaled.y << ", " << scaled.z << ", " << scaled.w << ")\n";

	agmath::Vector4 neg = -a;
	std::cout << "-a = (" << neg.x << ", " << neg.y << ", " << neg.z << ", " << neg.w << ")\n";

	agmath::Vector4 v{ 10.0f, 20.0f, 30.0f, 40.0f };
	v -= agmath::Vector4{ 1.0f, 2.0f, 3.0f, 4.0f };
	std::cout << "v -= (1,2,3,4) = (" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")\n";

	agmath::Vector4 e{ 1.0f, 2.0f, 3.0f, 4.0f };
	e[3] = 100.0f;
	std::cout << "e[3]=100 → e = (" << e.x << ", " << e.y << ", " << e.z << ", " << e.w << ")\n";

	agmath::Vector4 n{ 1.0f, 2.0f, 2.0f, 0.0f };
	std::cout << "Length(1,2,2,0) = " << n.Length() << '\n';
	std::cout << "LengthSquared(1,2,2,0) = " << n.LengthSquared() << '\n';

	agmath::Vector4 normalized = n.GetNormalized();
	std::cout << "Normalized = (" << normalized.x << ", "
		<< normalized.y << ", "
		<< normalized.z << ", "
		<< normalized.w << ")\n";
	std::cout << "IsNormalized = " << normalized.IsNormalized() << '\n';

	std::cout << "a == a = " << (a == a) << '\n';
	std::cout << "IsNearlyEqual  = " << a.IsNearlyEqual(a) << '\n';
	std::cout << "IsNearlyZero = " << a.IsNearlyZero() << '\n';

	agmath::Vector4 absV = agmath::Vector4{ -1.0f, -2.0f, -3.0f, -4.0f }.GetAbs();
	std::cout << "GetAbs(-1,-2,-3,-4) = (" << absV.x << ", " << absV.y << ", " << absV.z << ", " << absV.w << ")\n";

	std::cout << "Dot(a, b) = " << agmath::Dot(a, b) << '\n';

	std::cout << "Distance(a, b) = " << agmath::Distance(a, b) << '\n';

	agmath::Vector4 onto{ 1.0f, 0.0f, 0.0f, 0.0f };
	agmath::Vector4 projected = agmath::Project(a, onto);
	std::cout << "Project(a, X) = (" << projected.x << ", "
		<< projected.y << ", "
		<< projected.z << ", "
		<< projected.w << ")\n";

	agmath::Vector4 p{ 1.0f, 5.0f, 3.0f, 7.0f };
	agmath::Vector4 q{ 3.0f, 2.0f, 6.0f, 4.0f };

	agmath::Vector4 minV = agmath::Min(p, q);
	std::cout << "Min = (" << minV.x << ", " << minV.y << ", " << minV.z << ", " << minV.w << ")\n";

	agmath::Vector4 maxV = agmath::Max(p, q);
	std::cout << "Max = (" << maxV.x << ", " << maxV.y << ", " << maxV.z << ", " << maxV.w << ")\n";

	agmath::Vector4 clamped = agmath::Clamp(
		agmath::Vector4{ 5.0f, -1.0f, 2.0f, 8.0f },
		agmath::Vector4{ 0.0f, 0.0f, 0.0f, 0.0f },
		agmath::Vector4{ 3.0f, 3.0f, 3.0f, 3.0f });
	std::cout << "Clamp = (" << clamped.x << ", " << clamped.y << ", " << clamped.z << ", " << clamped.w << ")\n";

	agmath::Vector4 big{ 3.0f, 4.0f, 0.0f, 0.0f };
	agmath::Vector4 limited = agmath::ClampLength(big, 2.5f);
	std::cout << "ClampLength((3,4,0,0), 2.5) = (" << limited.x << ", " << limited.y << ", " << limited.z << ", " << limited.w << ")\n";

	agmath::Vector4 lerped = agmath::Lerp(a, b, 0.5f);
	std::cout << "Lerp(a, b, 0.5) = (" << lerped.x << ", " << lerped.y << ", " << lerped.z << ", " << lerped.w << ")\n";

	agmath::Vector4 moved = agmath::MoveTowards(a, b, 1.0f);
	std::cout << "MoveTowards(a, b, 1) = (" << moved.x << ", " << moved.y << ", " << moved.z << ", " << moved.w << ")\n";

	agmath::Vector4 s;
	s.Set(7.0f, 8.0f, 9.0f, 10.0f);
	std::cout << "Set(7,8,9,10) = (" << s.x << ", " << s.y << ", " << s.z << ", " << s.w << ")\n";

	agmath::Vector4 point{ 10.0f, 20.0f, 30.0f, 1.0f };
	agmath::Vector4 direction{ 1.0f, 0.0f, 0.0f, 0.0f };
	std::cout << "point (homogeneous) = (" << point.x << ", " << point.y << ", " << point.z << ", " << point.w << ")\n";
	std::cout << "direction (homogeneous) = (" << direction.x << ", " << direction.y << ", " << direction.z << ", " << direction.w << ")\n";

	agmath::Vector4 color{ 0.2f, 0.4f, 0.8f, 1.0f };
	std::cout << "RGBA color = (" << color.x << ", " << color.y << ", " << color.z << ", " << color.w << ")\n";

	return 0;
}
