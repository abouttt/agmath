#include <iostream>
#include <agmath/vector3.h>

int main()
{
	agmath::Vector3 a{ 1.0f, 2.0f, 3.0f };
	agmath::Vector3 b{ 4.0f, 5.0f, 6.0f };
	agmath::Vector3 zero;
	std::cout << "a = (" << a.x << ", " << a.y << ", " << a.z << ")\n";
	std::cout << "zero = (" << zero.x << ", " << zero.y << ", " << zero.z << ")\n";

	agmath::Vector3 up = agmath::Vector3::Up;
	agmath::Vector3 fwd = agmath::Vector3::Forward;
	std::cout << "Up = (" << up.x << ", " << up.y << ", " << up.z << ")\n";
	std::cout << "Forward = (" << fwd.x << ", " << fwd.y << ", " << fwd.z << ")\n";

	agmath::Vector3 sum = a + b;
	std::cout << "a + b = (" << sum.x << ", " << sum.y << ", " << sum.z << ")\n";

	agmath::Vector3 scaled = a * 2.0f;
	std::cout << "a * 2 = (" << scaled.x << ", " << scaled.y << ", " << scaled.z << ")\n";

	agmath::Vector3 neg = -a;
	std::cout << "-a = (" << neg.x << ", " << neg.y << ", " << neg.z << ")\n";

	std::cout << "Length(a) = " << a.Length() << '\n';
	std::cout << "LengthSquared(a) = " << a.LengthSquared() << '\n';

	agmath::Vector3 n = a.GetNormalized();
	std::cout << "Normalized(a) = (" << n.x << ", " << n.y << ", " << n.z << ")\n";
	std::cout << "IsNormalized = " << n.IsNormalized() << '\n';

	std::cout << "a == a = " << (a == a) << '\n';
	std::cout << "IsNearlyEqual = " << a.IsNearlyEqual(a) << '\n';
	std::cout << "IsNearlyZero = " << a.IsNearlyZero() << '\n';

	agmath::Vector3 absV = agmath::Vector3{ -1.0f, -2.0f, -3.0f }.GetAbs();
	std::cout << "GetAbs(-1,-2,-3) = (" << absV.x << ", " << absV.y << ", " << absV.z << ")\n";

	std::cout << "Dot(a, b) = " << agmath::Dot(a, b) << '\n';

	agmath::Vector3 c = agmath::Cross(agmath::Vector3{ 1.0f, 0.0f, 0.0f }, agmath::Vector3{ 0.0f, 1.0f, 0.0f });
	std::cout << "Cross(X, Y) = (" << c.x << ", " << c.y << ", " << c.z << ")\n";

	std::cout << "Distance(a, b) = " << agmath::Distance(a, b) << '\n';

	agmath::Vector3 xAxis{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 yAxis{ 0.0f, 1.0f, 0.0f };
	agmath::Vector3 zAxis{ 0.0f, 0.0f, 1.0f };
	std::cout << "Angle(X, Y) = " << agmath::Angle(xAxis, yAxis) << '\n';

	std::cout << "SignedAngle(X, Y, Z) = " << agmath::SignedAngle(xAxis, yAxis, zAxis) << '\n';
	std::cout << "SignedAngle(X, Y, -Z) = " << agmath::SignedAngle(xAxis, yAxis, -zAxis) << '\n';

	agmath::Vector3 dir{ 1.0f, -1.0f, 0.0f };
	agmath::Vector3 normal{ 0.0f, 1.0f, 0.0f };
	agmath::Vector3 reflected = agmath::Reflect(dir, normal);
	std::cout << "Reflect((1,-1,0),(0,1,0)) = (" << reflected.x << ", " << reflected.y << ", " << reflected.z << ")\n";

	agmath::Vector3 projected = agmath::Project(a, xAxis);
	std::cout << "Project(a, X) = (" << projected.x << ", " << projected.y << ", " << projected.z << ")\n";

	agmath::Vector3 onPlane = agmath::ProjectOnPlane(a, normal);
	std::cout << "ProjectOnPlane(a, Y) = (" << onPlane.x << ", " << onPlane.y << ", " << onPlane.z << ")\n";

	agmath::Vector3 normalOut{ 0.0f, 1.0f, 1.0f };
	agmath::Vector3 tangentOut{ 1.0f, 0.0f, 0.0f };
	agmath::Vector3 binormalOut;
	agmath::OrthoNormalize(normalOut, tangentOut, binormalOut);
	std::cout << "OrthoNormalize:\n";
	std::cout << "  normal = (" << normalOut.x << ", " << normalOut.y << ", " << normalOut.z << ")\n";
	std::cout << "  tangent = (" << tangentOut.x << ", " << tangentOut.y << ", " << tangentOut.z << ")\n";
	std::cout << "  binormal = (" << binormalOut.x << ", " << binormalOut.y << ", " << binormalOut.z << ")\n";

	agmath::Vector3 lerped = agmath::Lerp(a, b, 0.5f);
	std::cout << "Lerp(a, b, 0.5) = (" << lerped.x << ", " << lerped.y << ", " << lerped.z << ")\n";

	agmath::Vector3 moved = agmath::MoveTowards(a, b, 1.0f);
	std::cout << "MoveTowards(a, b, 1) = (" << moved.x << ", " << moved.y << ", " << moved.z << ")\n";

	agmath::Vector3 clamped = agmath::ClampLength(a, 2.0f);
	std::cout << "ClampLength(a, 2) = (" << clamped.x << ", " << clamped.y << ", " << clamped.z << ")\n";

	return 0;
}
