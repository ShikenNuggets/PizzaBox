#include "Transform.h"
#include "../Math/Matrix.h"

using namespace PizzaBox;

const Vector3 Transform::worldForward = Vector3(0.0f, 0.0f, -1.0f);
const Vector3 Transform::worldUp =		Vector3(0.0f, 1.0f, 0.0f);
const Vector3 Transform::worldRight =	Vector3(1.0f, 0.0f, 0.0f);

Transform::Transform(Vector3 pos, Euler rot, Vector3 scale) : parent(nullptr), localPosition(pos), localRotation(rot.ToQuaternion()), localScale(scale){
	CalculateDirectionVectors();
}

Transform::Transform(Transform* parent_, Vector3 pos, Euler rot, Vector3 scale) : parent(parent_), localPosition(pos), localRotation(rot.ToQuaternion()), localScale(scale){
	CalculateDirectionVectors();
}

Transform::~Transform(){
}

Matrix4 Transform::GetTransformation() const{
	//Translation Matrix
	Matrix4 positionMatrix = Matrix4::Translate(localPosition);

	//Rotation Matrix
	Matrix4 rotationMatrix = localRotation.ToMatrix4();

	//Scale Matrix
	Matrix4 scaleMatrix = Matrix4::Scale(localScale);
	
	if(parent == nullptr){
		return (positionMatrix * (rotationMatrix * scaleMatrix));
	}else{
		return parent->GetTransformation() * (positionMatrix * (rotationMatrix * scaleMatrix));
	}
}

void Transform::Translate(const Vector3& translation_){
	localPosition += translation_;
}

void Transform::Rotate(const Euler& rotation_){
	Rotate(rotation_.ToQuaternion());
}

void Transform::Rotate(float x_, float y_, float z_){
	Rotate(Euler(x_, y_, z_).ToQuaternion());
}

void Transform::Rotate(const Matrix3& rotation_){
	Rotate(rotation_.ToQuaternion());
}

//All other Rotate overloads should use this
void Transform::Rotate(const Quaternion& rotation_){
	localRotation *= rotation_;
	CalculateDirectionVectors();
}

Vector3 Transform::GlobalPosition() const{
	if(parent == nullptr){
		return localPosition;
	}else{
		return localPosition + parent->GlobalPosition();
	}
}

Euler Transform::GlobalRotation() const{
	return GlobalRotationQuat().ToEuler();
}

Quaternion Transform::GlobalRotationQuat() const{
	if(parent == nullptr){
		return localRotation;
	}else{
		return localRotation * parent->GlobalRotationQuat();
	}
}

Vector3 Transform::GlobalScale() const{
	if(parent == nullptr){
		return localScale;
	}else{
		Vector3 pG = parent->GlobalScale();
		return Vector3(localScale.x * pG.x, localScale.y * pG.y, localScale.z * pG.z);
	}
}

Transform* Transform::GetParent() const{
	return parent;
}

Vector3 Transform::GetPosition() const{
	return localPosition;
}

Euler Transform::GetRotation() const{
	return localRotation.ToEuler();
}

Quaternion Transform::GetRotationQuat() const{
	return localRotation;
}

Vector3 Transform::GetScale() const{
	return localScale;
}

Vector3 Transform::GetForward() const{
	return forward;
}

Vector3 Transform::GetUp() const{ 
	return up; 
}

Vector3 Transform::GetRight() const{ 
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

void Transform::SetRotation(const Euler& rotation_){
	SetRotation(rotation_.ToQuaternion());
}

void Transform::SetRotation(const float x, const float y, const float z){
	SetRotation(Euler(x, y, z).ToQuaternion());
}

void Transform::SetRotation(const Matrix3& rotation_){
	SetRotation(rotation_.ToQuaternion());
}

//All other SetRotation overloads should use this
void Transform::SetRotation(const Quaternion& rotation_){
	localRotation = rotation_;
	CalculateDirectionVectors();
}

void Transform::SetScale(const Vector3& scale_){
	localScale = scale_;
}

void Transform::SetScale(const float x, const float y, const float z){
	SetScale(Vector3(x, y, z));
}

void Transform::SetScale(const float s_){
	SetScale(Vector3(s_, s_, s_));
}

//void Transform::SetForward(const Vector3& forward_){
//	forward = forward_;
//}
//
//void Transform::SetForward(const float x, const float y, const float z){
//	forward = Vector3(x, y, z);
//}
//
//void Transform::SetUp(const Vector3& up_){
//	up = up_;
//}
//
//void Transform::SetUp(const float x, const float y, const float z){
//	up = Vector3(x, y, z);
//}
//
//void Transform::SetRight(const Vector3& right_){
//	right = right_;
//}
//
//void Transform::SetRight(const float x, const float y, const float z){
//	right = Vector3(x, y, z);
//}

void Transform::CalculateDirectionVectors(){
	Matrix4 rotationMatrix = GlobalRotation().ToMatrix4();

	forward = rotationMatrix * worldForward;
	up = rotationMatrix * worldUp;
	right = rotationMatrix * worldRight;
}