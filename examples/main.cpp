#include <iostream>
#include <agmath/utilities.h>

int main()
{
	std::cout << "PI = " << agmath::PI << '\n';
	std::cout << "Deg2Rad = " << agmath::Deg2Rad << '\n';
	std::cout << "Abs(-3.5f) = " << agmath::Abs(-3.5f) << '\n';
	std::cout << "Clamp(15, 0, 10) = " << agmath::Clamp(15.0f, 0.0f, 10.0f) << '\n';
	std::cout << "Clamp01(1.5f) = " << agmath::Clamp01(1.5f) << '\n';
	std::cout << "IsNearlyEqual(1, 1 + 1e-7f) = " << agmath::IsNearlyEqual(1.0f, 1.0f + 1e-7f) << '\n';
	std::cout << "Mod(-7, 3) = " << agmath::Mod(-7, 3) << '\n';
	std::cout << "PingPong(7, 5) = " << agmath::PingPong(7.0f, 5.0f) << '\n';
	std::cout << "WrapAngle(270) = " << agmath::WrapAngle(270.0f) << '\n';
	std::cout << "DeltaAngle(170, -170) = " << agmath::DeltaAngle(170.0f, -170.0f) << '\n';
	std::cout << "Lerp(0, 100, 0.25) = " << agmath::Lerp(0.0f, 100.0f, 0.25f) << '\n';
	std::cout << "SmoothStep(0, 100, 0.5) = " << agmath::SmoothStep(0.0f, 100.0f, 0.5f) << '\n';
	std::cout << "RoundToInt(2.5f) = " << agmath::RoundToInt(2.5f) << '\n';
	std::cout << "Snap(7.3f, 0.5f) = " << agmath::Snap(7.3f, 0.5f) << '\n';
	std::cout << "Pow(2, 10) = " << agmath::Pow(2.0f, 10.0f) << '\n';
	std::cout << "Sqrt(16) = " << agmath::Sqrt(16.0f) << '\n';
	std::cout << "Sin(HalfPI) = " << agmath::Sin(agmath::HalfPI) << '\n';
	std::cout << "Log2(8) = " << agmath::Log2(8.0f) << '\n';
	std::cout << "NextPowerOfTwo(5) = " << agmath::NextPowerOfTwo(5) << '\n';

	return 0;
}
