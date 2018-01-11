#include "Transform.h"
#include "../Math/Matrix3.h"

using namespace Vault;

const Vector3 Transform::worldForward = Vector3(0.0f, 0.0f, -1.0f);
const Vector3 Transform::worldUp =		Vector3(0.0f, 1.0f, 0.0f);
const Vector3 Transform::worldRight =	Vector3(1.0f, 0.0f, 0.0f);

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : parent(nullptr), localPosition(pos), localRotation(rot), localScale(scale){
	CalculateDirectionVectors();
}

Transform::Transform(Transform* parent_, Vector3 pos, Vector3 rot, Vector3 scale) : parent(parent_), localPosition(pos), localRotation(rot), localScale(scale){
	CalculateDirectionVectors();
}

Transform::~Transform(){
}

Matrix4 Transform::GetTransformation(){
	//Translation Matrix
	Matrix4 positionMatrix = MatrixMath::Translate(localPosition);

	//Rotation Matrix
	Matrix4 rotationMatrix = MatrixMath::EulerToMatrix(localRotation);

	//Scale Matrix
	Matrix4 scaleMatrix = MatrixMath::Scale(localScale);
	
	if(parent == nullptr){
		return (positionMatrix * (rotationMatrix * scaleMatrix));
	}else{
		return parent->GetTransformation() * (positionMatrix * (rotationMatrix * scaleMatrix));
	}
}

Vector3 Transform::GlobalPosition(){
	if(parent == nullptr){
		return localPosition;
	}else{
		return localPosition + parent->GlobalPosition();
	}
}

Vector3 Transform::GlobalRotation(){
	if(parent == nullptr){
		return localRotation;
	}else{
		return localRotation + parent->GlobalRotation();
	}
}

Vector3 Transform::GlobalScale(){
	if(parent == nullptr){
		return localScale;
	}else{
		Vector3 pG = parent->GlobalScale();
		return Vector3(localScale.x * pG.x, localScale.y * pG.y, localScale.z * pG.z);
	}
}

Transform* Transform::GetParent(){
	return parent;
}

Vector3 Transform::GetPosition(){
	return localPosition;
}

Vector3 Transform::GetRotation(){
	return localRotation;
}

Vector3 Transform::GetScale(){
	return localScale;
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

void Transform::SetParent(Transform* parent_){
	parent = parent_;
}

void Transform::SetPosition(const Vector3& postion_){
	localPosition = postion_;
}

void Transform::SetPosition(const float x, const float y, const float z){
	localPosition = Vector3(x, y, z);
}

void Transform::SetRotation(const Vector3& rotation_){
	localRotation = rotation_;
	CalculateDirectionVectors();
}

void Transform::SetRotation(const float x, const float y, const float z){
	SetRotation(Vector3(x, y, z));
}

void Transform::SetScale(const Vector3& scale_){
	localScale = scale_;
}

void Transform::SetScale(const float x, const float y, const float z){
	localScale = Vector3(x, y, z);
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
	Matrix4 rotationMatrix = MatrixMath::EulerToMatrix(GlobalRotation());

	forward = rotationMatrix * worldForward;
	up = rotationMatrix * worldUp;
	right = rotationMatrix * worldRight;
}