#include "Transform.h"

using namespace Vault;

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : position(pos), rotation(rot), scale(scale), angle(0.0f),forward(Vector3(0.0f, 0.0f, -1.0f)), up(Vector3(0.0f, 1.0f, 0.0f)), right(Vector3())
{}

Transform::~Transform(){}

//TODO - Needs to finish rotation matrix before this method works
Matrix4 Transform::GetTransformation(){
	//Translation Matrix
	Matrix4 positionMatrix = Matrix4(	1.0f, 0.0f, 0.0f, 0.0f,
								0.0f, 1.0f, 0.0f, 0.0f,
								0.0f, 0.0f, 1.0f, 0.0f,
								position.x, position.y, position.z, 1.0f);
	Matrix4 rotationMatrix;
	//Rotation Matrix														
	if(rotation.x < VaultMath::nearZero() && rotation.y < VaultMath::nearZero() && rotation.z < VaultMath::nearZero() && rotation.x > -(VaultMath::nearZero()) &&
		rotation.y > -(VaultMath::nearZero()) && rotation.z > -(VaultMath::nearZero())){
		rotationMatrix = InitIdentity();
	}else{
		rotationMatrix = InitRotationM();
	}

	//Scale Matrix
	Matrix4 scaleMatrix = Matrix4(	scale.x, 0.0f, 0.0f, 0.0f,
							0.0f, scale.y, 0.0f, 0.0f,
							0.0f, 0.0f, scale.z, 0.0f,
							0.0f, 0.0f, 0.0f, 1.0f);

	return (positionMatrix * (rotationMatrix * scaleMatrix));
}

Vector3 Transform::GetPosition(){
	return position;
}

void Transform::SetPosition(Vector3 postion_){
	position = postion_;
}

void Transform::SetPosition(float x, float y, float z){
	position = Vector3(x,y,z);
}

Vector3 Transform::GetRotation(){
	return rotation;
}

void Transform::SetRotation(float angle_, Vector3 rotation_){
	rotation = rotation_;
	angle = angle_;
}

void Transform::SetRotation(float angle_, float x, float y, float z){
	rotation = Vector3(x, y, z);
	angle = angle_;
}

Vector3 Transform::GetScale(){
	return scale;
}

void Transform::SetScale(Vector3 scale_){
	scale = scale_;
}

void Transform::SetScale(float x, float y, float z){
	scale = Vector3(x, y, z);
}
Vector3 Transform::GetForward() { return forward; }
void Transform::SetForward(Vector3 forward_) {
	forward = forward_;
}
void Transform::SetForward(float x, float y, float z) {
	forward = Vector3(x, y, z);
}

Vector3 Transform::GetUp() { return up; }
void Transform::SetUp(Vector3 up_) {
	up = up_;
}
void Transform::SetUp(float x, float y, float z) {
	up = Vector3(x, y, z);
}

Vector3 Transform::GetRight() { return right; }
void Transform::SetRight(Vector3 right_) {
	right = right_;
}
void Transform::SetRight(float x, float y, float z) {
	right = Vector3(x, y, z);
}
Matrix4 Transform::InitRotationM(){
	return MatrixMath::Rotate(angle, rotation);
}

//TODO - There should probably be a function on the Matrix itself which returns an identity matrix
Matrix4 Transform::InitIdentity(){
	return Matrix4(
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
}