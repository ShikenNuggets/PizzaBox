#include "Transform.h"
#include "../Math/Matrix3.h"

using namespace Vault;

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : position(pos), rotation(rot), scale(scale), angle(0.0f), 
	forward(Vector3(0.0f, 0.0f, -1.0f)), up(Vector3(0.0f, 1.0f, 0.0f)), right(Vector3(1.0f, 0.0f, 0.0f)){
}

Transform::~Transform(){}

Matrix4 Transform::GetTransformation(){
	//Translation Matrix
	Matrix4 positionMatrix = MatrixMath::Translate(position);

	//Rotation Matrix
	Matrix4 rotationMatrix = Matrix4::Identity();

	const float magnitude = sqrt(rotation.x * rotation.x) + (rotation.y * rotation.y) + (rotation.z * rotation.z);
	if(magnitude >= VaultMath::NearZero() || magnitude <= -VaultMath::NearZero()){
		rotationMatrix = MatrixMath::Rotate(angle, rotation);
		//rotation for directional vector
		// Yaw Matrix
		Matrix4 MY = Matrix4(
			cos(VaultMath::ConvertToRadians(angle * rotation.y)), -sin(VaultMath::ConvertToRadians(angle * rotation.y)), 0, 0,
			sin(VaultMath::ConvertToRadians(angle * rotation.y)), cos(VaultMath::ConvertToRadians(angle * rotation.y)), 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1
		);
		// Pitch Matrix
		Matrix4 MP = Matrix4(
			cos(VaultMath::ConvertToRadians(angle * rotation.x)), 0, sin(VaultMath::ConvertToRadians(angle * rotation.x)), 0,
			0, 1, 0, 0,
			-sin(VaultMath::ConvertToRadians(angle * rotation.x)), 0, cos(VaultMath::ConvertToRadians(angle * rotation.x)), 0,
			0, 0, 0, 1
		);
		// Roll Matrix 
		Matrix4 MR = Matrix4(
			1, 0, 0, 0,
			0, cos(VaultMath::ConvertToRadians(angle * rotation.z)), -sin(VaultMath::ConvertToRadians(angle * rotation.z)), 0,
			0, sin(VaultMath::ConvertToRadians(angle * rotation.z)), cos(VaultMath::ConvertToRadians(angle * rotation.z)), 0,
			0, 0, 0, 1
		);
		Matrix4 M = MR *  MP * MY;
		//rotation affect to the Forward vector
		float xp = (M[0] * forward.x + M[4] * forward.y + M[8] * forward.z);
		float yp = (M[1] * forward.x + M[5] * forward.y + M[9] * forward.z);
		float zp = (M[2] * forward.x + M[6] * forward.y + M[10] * forward.z);
		SetForward(xp, yp, zp);
		//rotation affect to the Right vector
		float xo = (M[0] * right.x + M[4] * right.y + M[8] * right.z);
		float yo = (M[1] * right.x + M[5] * right.y + M[9] * right.z);
		float zo = (M[2] * right.x + M[6] * right.y + M[10] * right.z);
		SetRight(xo, yo, zo);
		//rotation affect to the Up vector
		SetUp(VaultMath::Normalize(VaultMath::Cross(forward, right)));
		
	}

	//Scale Matrix
	Matrix4 scaleMatrix = MatrixMath::Scale(scale);
	
	return (positionMatrix * (rotationMatrix * scaleMatrix));
}

Vector3 Transform::GetPosition(){
	return position;
}

Vector3 Transform::GetRotation(){
	return rotation;
}

Vector3 Transform::GetScale(){
	return scale;
}

Vector3 Transform::GetForward(){
	return forward;
}

Vector3 Transform::GetUp(){ 
	return up; 
}

Vector3 Transform::GetRight(){ 
	return right;
}
float Transform::GetAngle() {
	return angle;
}
void Transform::SetPosition(const Vector3& postion_){
	position = postion_;
}

void Transform::SetPosition(const float x, const float y, const float z){
	position = Vector3(x, y, z);
}

void Transform::SetRotation(const float angle_, const Vector3& rotation_){
	rotation = rotation_;
	angle = angle_;
}

void Transform::SetRotation(const float angle_, const float x, const float y, const float z){
	SetRotation(angle_, Vector3(x, y, z));
}

void Transform::SetScale(const Vector3& scale_){
	scale = scale_;
}

void Transform::SetScale(const float x, const float y, const float z){
	scale = Vector3(x, y, z);
}

void Transform::SetForward(const Vector3& forward_){
	forward = forward_;
}

void Transform::SetForward(const float x, const float y, const float z){
	forward = Vector3(x, y, z);
}

void Transform::SetUp(const Vector3& up_){
	up = up_;
}

void Transform::SetUp(const float x, const float y, const float z){
	up = Vector3(x, y, z);
}

void Transform::SetRight(const Vector3& right_){
	right = right_;
}

void Transform::SetRight(const float x, const float y, const float z){
	right = Vector3(x, y, z);
}
