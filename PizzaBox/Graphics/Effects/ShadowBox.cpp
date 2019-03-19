#include "ShadowBox.h"
#include "Graphics/Camera.h"
#include "Math/Math.h"

#include "Graphics/RenderEngine.h"
using namespace PizzaBox;

ShadowBox::ShadowBox() : offset(10.0f), shadowDistance(100.0f), up(Vector4(0.0f, 1.0f, 0.0f, 0.0f)),
							forward(Vector4(0.0f, 0.0f, -1.0f, 0.0f)), lightViewMatrix(Matrix4::Identity()){

											//    FOV
	float fov = 45.0f;
	float nearPlane = 0.1f;
	float aspect = RenderEngine::ScreenSize().x / RenderEngine::ScreenSize().y;
	farWidth = shadowDistance * Math::Tan(fov);
	nearWidth = nearPlane * Math::Tan(fov);
	farHeight = farWidth / aspect;
	nearHeight = nearWidth / aspect;
}


ShadowBox::~ShadowBox() {

}

void ShadowBox::UpdateBox(const Camera* cam) {
	Matrix4 rotation = cam->GetGameObject()->GlobalRotationQuat().ToMatrix4();
	Vector4 tempForward = rotation * forward;
	Vector3 forwardVector = Vector3(tempForward.x, tempForward.y, tempForward.z);

	Vector3 toFar = forwardVector;
	toFar = toFar * shadowDistance;
	Vector3 toNear = forwardVector;
	toNear *= 0.1f;				// <--- this would be the near plane hardcoded for now
	Vector3 centerNear = toNear + cam->GetGameObject()->GetPosition();
	Vector3 centerFar = toFar + cam->GetGameObject()->GetPosition();

	std::vector<Vector4> points = CalculateFrustumVertices(rotation, forwardVector, centerNear, centerFar);

	bool first = true;
	for (Vector4 point : points) {
		if (first) {
			minX = point.x;
			maxX = point.x;
			minY = point.y;
			maxY = point.y;
			minZ = point.z;
			maxZ = point.z;
			first = false;
			continue;
		}

		if (point.x > maxX) {
			maxX = point.x;
		} else if (point.x < minX) {
			minX = point.x;
		}

		if (point.y > maxY) {
			maxY = point.y;
		} else if (point.y < minY) {
			minY = point.y;
		}

		if (point.z > maxZ) {
			maxZ = point.z;
		} else if (point.z < minZ) {
			minZ = point.z;
		}
	}
	maxZ += offset;
}
 
Vector3 ShadowBox::GetCenter() {
	/*
		Calculates the center of the "view cuboid" in light space first, and then
		converts this to world space using the inverse light's view matrix.

		return The center of the "view cuboid" in world space.
	*/
	float x = (minX + maxX) / 2.0f;
	float y = (minY + maxY) / 2.0f;
	float z = (minZ + maxZ) / 2.0f; 
	Vector4 center = Vector4(x, y, z, 1.0f);
	
	Matrix4 temp = lightViewMatrix.Inverse(); 
	center = temp * center;

	return  Vector3(center.x, center.y, center.z);
}

std::vector<Vector4> ShadowBox::CalculateFrustumVertices(Matrix4 rot, Vector3 forward, Vector3 centerNear, Vector3 centerFar) {
	Vector4 temp;
	temp = rot * up;
	Vector3 upVector = Vector3(temp.x, temp.y, temp.z);
	Vector3 rightVector = Vector3::Cross(forward, upVector);
	Vector3 downVector = -upVector;
	Vector3 leftVector = -rightVector;
	Vector3 farTop = centerFar + (upVector * farHeight);
	Vector3 farBottom = centerFar + (downVector * farHeight);
	Vector3 nearTop = centerNear + (upVector * nearHeight);
	Vector3 nearBottom = centerNear + (downVector * nearHeight);

	std::vector<Vector4> points;
	points.push_back(CalculateLightSpaceFrustumCorner(farTop, rightVector, farWidth));
	points.push_back(CalculateLightSpaceFrustumCorner(farTop, leftVector, farWidth));
	points.push_back(CalculateLightSpaceFrustumCorner(farBottom, rightVector, farWidth));
	points.push_back(CalculateLightSpaceFrustumCorner(farBottom, leftVector, farWidth));
	points.push_back(CalculateLightSpaceFrustumCorner(nearTop, rightVector, nearWidth));
	points.push_back(CalculateLightSpaceFrustumCorner(nearTop, leftVector, nearWidth));
	points.push_back(CalculateLightSpaceFrustumCorner(nearBottom, rightVector, nearWidth));
	points.push_back(CalculateLightSpaceFrustumCorner(nearBottom, leftVector, nearWidth));
	return points;
}

/*
	 Calculates one of the corner vertices of the view frustum in world space
	 and converts it to light space.
	
	 param startPoint - the starting center point on the view frustum.
	 param direction - the direction of the corner from the start point.
	 param width - the distance of the corner from the start point.

	 return - The relevant corner vertex of the view frustum in light space.
*/
Vector4 ShadowBox::CalculateLightSpaceFrustumCorner(Vector3 startPoint, Vector3 direction, float width) {
	Vector3 point = startPoint + (direction * width);
	Vector4 point4 = Vector4(point.x, point.y, point.z, 1.0f); 
	point4 = lightViewMatrix * point4;
	return point4;
}

Matrix4 ShadowBox::CalculateCameraRotationMatrix(const Camera* cam) {
	Matrix4 rotation = Matrix4::Identity();
	rotation =  Matrix4::Rotate(-cam->GetGameObject()->GetRotation().y,   Vector3(0, 1, 0));
	rotation *= Matrix4::Rotate(-cam->GetGameObject()->GetRotation().x,   Vector3(1, 0, 0));
	return rotation;
}