#include <iostream>
#include <agmath/quaternion.h>
#include <agmath/vector3.h>

int main()
{
	agmath::Quaternion id = agmath::Quaternion::Identity;
	std::cout << "Identity = (" << id.x << ", " << id.y << ", " << id.z << ", " << id.w << ")\n";

	agmath::Quaternion q90 = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);
	std::cout << "AngleAxis(90, Z) = (" << q90.x << ", " << q90.y << ", " << q90.z << ", " << q90.w << ")\n";

	agmath::Quaternion euler = agmath::Euler(30.0f, 45.0f, 60.0f);
	std::cout << "Euler(30, 45, 60) = (" << euler.x << ", " << euler.y << ", " << euler.z << ", " << euler.w << ")\n";

	agmath::Vector3 v = agmath::Vector3::Right;
	agmath::Vector3 rotated = q90 * v;
	std::cout << "q90 * Right = (" << rotated.x << ", " << rotated.y << ", " << rotated.z << ")\n";

	agmath::Quaternion qx = agmath::AngleAxis(90.0f, agmath::Vector3::Right);
	agmath::Quaternion qz = agmath::AngleAxis(90.0f, agmath::Vector3::Forward);

	agmath::Vector3 v1 = (qz * qx) * agmath::Vector3::Up;
	agmath::Vector3 v2 = (qx * qz) * agmath::Vector3::Up;
	std::cout << "(qz * qx) * Up = (" << v1.x << ", " << v1.y << ", " << v1.z << ")\n";
	std::cout << "(qx * qz) * Up = (" << v2.x << ", " << v2.y << ", " << v2.z << ")\n";

	std::cout << "Length(Identity) = " << id.Length() << '\n';
	std::cout << "IsNormalized = " << q90.IsNormalized() << '\n';

	agmath::Quaternion q45 = agmath::AngleAxis(45.0f, agmath::Vector3::Forward);
	std::cout << "Angle(id, q90) = " << agmath::Angle(id, q90) << '\n';
	std::cout << "Angle(id, q45) = " << agmath::Angle(id, q45) << '\n';

	agmath::Quaternion q270 = agmath::AngleAxis(270.0f, agmath::Vector3::Forward);
	float angle;
	agmath::Vector3 axis;
	q270.ToAngleAxis(angle, axis);
	std::cout << "ToAngleAxis(270 deg Z) -> angle = " << angle << ", axis = (" << axis.x << ", " << axis.y << ", " << axis.z << ")\n";

	agmath::Vector3 e = euler.ToEulerAngles();
	std::cout << "ToEulerAngles -> (" << e.x << ", " << e.y << ", " << e.z << ")\n";

	agmath::Quaternion fromTo = agmath::FromToRotation(agmath::Vector3::Right, agmath::Vector3::Up);
	agmath::Vector3 rotatedFromTo = fromTo * agmath::Vector3::Right;
	std::cout << "FromToRotation(Right, Up) * Right = (" << rotatedFromTo.x << ", " << rotatedFromTo.y << ", " << rotatedFromTo.z << ")\n";

	agmath::Quaternion look = agmath::LookRotation(agmath::Vector3::Right, agmath::Vector3::Up);
	agmath::Vector3 lookForward = look * agmath::Vector3::Forward;
	std::cout << "LookRotation(Right, Up) * Forward = (" << lookForward.x << ", " << lookForward.y << ", " << lookForward.z << ")\n";

	agmath::Quaternion inv = agmath::Inverse(q90);
	agmath::Quaternion product = q90 * inv;
	std::cout << "q90 * Inverse(q90) is Identity: " << product.IsSameRotation(id) << '\n';

	agmath::Quaternion lerpMid = agmath::Lerp(id, q90, 0.5f);
	agmath::Quaternion slerpMid = agmath::Slerp(id, q90, 0.5f);
	std::cout << "Lerp(id, q90, 0.5)  is 45 deg: " << lerpMid.IsSameRotation(q45) << '\n';
	std::cout << "Slerp(id, q90, 0.5) is 45 deg: " << slerpMid.IsSameRotation(q45) << '\n';

	agmath::Quaternion partial = agmath::RotateTowards(id, q90, 30.0f);
	std::cout << "RotateTowards(id, q90, 30) = " << agmath::Angle(id, partial) << " deg from identity\n";

	agmath::Quaternion reached = agmath::RotateTowards(id, q90, 1000.0f);
	std::cout << "RotateTowards(id, q90, 1000) is q90: " << reached.IsSameRotation(q90) << '\n';

	agmath::Vector3 axisX = q90.GetAxisX();
	agmath::Vector3 axisY = q90.GetAxisY();
	agmath::Vector3 axisZ = q90.GetAxisZ();
	std::cout << "q90 axes: X=(" << axisX.x << "," << axisX.y << "," << axisX.z << "), "
		<< "Y=(" << axisY.x << "," << axisY.y << "," << axisY.z << "), "
		<< "Z=(" << axisZ.x << "," << axisZ.y << "," << axisZ.z << ")\n";

	return 0;
}
