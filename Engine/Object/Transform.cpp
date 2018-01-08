#include "Transform.h"

using namespace Vault;

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : position(pos), rotation(rot), scale(scale), angle(0.0f), forward(Vector3(0.0f, 0.0f, -1.0f)), up(Vector3(0.0f, 1.0f, 0.0f)), right(Vector3(1.0f, 0.0f, 0.0f)){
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

		////rotation affect to the Forward vector
		//SetForward(cos(VaultMath::ConvertToRadians(angle * rotation.y)) * cos(VaultMath::ConvertToRadians(angle * rotation.x)),
		//	sin(VaultMath::ConvertToRadians(angle * rotation.x)),
		//	sin(VaultMath::ConvertToRadians(angle * rotation.y)) * cos(VaultMath::ConvertToRadians(angle * rotation.x)));
		////rotation affect to the Right vector
		//if (rotation.y > 0) {
		//	SetRight(Vector3::RotateOnY(angle, right));
		//}
		//if (rotation.z  > 0) {
		//	SetRight(Vector3::RotateOnZ(angle, right));

		//}
		//if (rotation.x  > 0) {
		//	SetRight(Vector3::RotateOnX(angle, right));
		//}
		////rotation affect to the Up vector
		//SetUp(VaultMath::Cross(right, forward).Normalized());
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
