#include "Transform.h"
#include "../Math/Matrix3.h"

using namespace Vault;

const Vector3 Transform::worldForward = Vector3(0.0f, 0.0f, -1.0f);
const Vector3 Transform::worldUp =		Vector3(0.0f, 1.0f, 0.0f);
const Vector3 Transform::worldRight =	Vector3(1.0f, 0.0f, 0.0f);

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : position(pos), rotation(rot), scale(scale), 
	forward(worldForward), up(worldUp), right(worldRight){
	CalculateDirectionVectors();
}

Transform::~Transform(){
}

Matrix4 Transform::GetTransformation(){
	//Translation Matrix
	Matrix4 positionMatrix = MatrixMath::Translate(position);

	//Rotation Matrix
	Matrix4 rotationMatrix =	MatrixMath::Rotate(rotation.z, Vector3(0.0f, 0.0f, 1.0f)) * 
								MatrixMath::Rotate(rotation.x, Vector3(1.0f, 0.0f, 0.0f)) * 
								MatrixMath::Rotate(rotation.y, Vector3(0.0f, 1.0f, 0.0f));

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

void Transform::SetRotation(const Vector3& rotation_){
	rotation = rotation_;
	CalculateDirectionVectors();
}

void Transform::SetRotation(const float x, const float y, const float z){
	SetRotation(Vector3(x, y, z));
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

void Transform::CalculateDirectionVectors(){
	Matrix4 rotationMatrix =	MatrixMath::Rotate(rotation.z, Vector3(0.0f, 0.0f, 1.0f)) * 
								MatrixMath::Rotate(rotation.x, Vector3(1.0f, 0.0f, 0.0f)) * 
								MatrixMath::Rotate(rotation.y, Vector3(0.0f, 1.0f, 0.0f));

	forward = rotationMatrix * worldForward;
	up = rotationMatrix * worldUp;
	right = rotationMatrix * worldRight;
}