#include "Trackball.h"

#include "../Math/VaultMath.h"

using namespace Vault;

//The math for this was taken from www.khronos.org/opengl/wiki/Object_Mouse_Trackball

Trackball::Trackball(const ScreenCoordinate& windowSize){
	SetWindowDimensions(windowSize);
}

Trackball::~Trackball(){
}

void Trackball::SetWindowDimensions(const ScreenCoordinate& windowSize){
	inverseNDC = MatrixMath::Inverse(MatrixMath::ViewportNDC(windowSize.x, windowSize.y));
}

void Trackball::OnLeftMouseDown(const ScreenCoordinate& mousePos){
	startVector = GetMouseVector(mousePos);
}

void Trackball::OnMouseMove(const ScreenCoordinate& mousePos){
	endVector = GetMouseVector(mousePos);
	const float cosAngle = VaultMath::Dot(startVector, endVector);
	const float angle = VaultMath::ConvertToDegrees(acos(cosAngle));
	const Vector3 rotAxis = VaultMath::Cross(startVector, endVector);

	if((rotAxis.x > VaultMath::NearZero() || rotAxis.x < -VaultMath::NearZero()) && (rotAxis.y > VaultMath::NearZero() || rotAxis.y < -VaultMath::NearZero()) && (rotAxis.z > VaultMath::NearZero() || rotAxis.z < -VaultMath::NearZero())){
		mouseRotationMatrix = MatrixMath::Rotate(angle, rotAxis) * mouseRotationMatrix;
	}

	startVector = endVector;
}

const Vector3 Trackball::GetMouseVector(const ScreenCoordinate& mousePos) const{
	Vector3 mousePosition(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y), 0.0f);
	Vector3 v = inverseNDC * mousePosition;

	float xSquared = v.x * v.x;
	float ySquared = v.y * v.y;

	if(xSquared + ySquared <= 0.5f){
		v.z = sqrt(1.0f - (xSquared + ySquared));
	}else{
		v.z = 0.5f / sqrt(xSquared + ySquared);
		v = VaultMath::Normalize(v);
	}

	return v;
}