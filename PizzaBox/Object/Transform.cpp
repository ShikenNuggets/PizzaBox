#include "Transform.h"

#include <rttr/registration.h>

#include "Math/Matrix.h"

using namespace PizzaBox;

const Vector3 Transform::worldForward = Vector3(0.0f, 0.0f, -1.0f);
const Vector3 Transform::worldUp =		Vector3(0.0f, 1.0f, 0.0f);
const Vector3 Transform::worldRight =	Vector3(1.0f, 0.0f, 0.0f);

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<Transform>("Transform")
		.constructor()
		.property_readonly("worldForward", &Transform::worldForward)
		.property_readonly("worldUp", &Transform::worldUp)
		.property_readonly("worldRight", &Transform::worldRight)
		.method("GetTransformation", &Transform::GetTransformation)
		.method("Translate", static_cast<void(Transform::*)(const Vector3&)>(&Transform::Translate))
		.method("Translate", static_cast<void(Transform::*)(float, float, float)>(&Transform::Translate))
		.method("Rotate", static_cast<void(Transform::*)(const Euler&)>(&Transform::Rotate))
		.method("Rotate", static_cast<void(Transform::*)(float, float, float)>(&Transform::Rotate))
		.method("Rotate", static_cast<void(Transform::*)(const Matrix3&)>(&Transform::Rotate))
		.method("Rotate", static_cast<void(Transform::*)(const Quaternion&)>(&Transform::Rotate))
		.method("GlobalPosition", &Transform::GlobalPosition)
		.method("GlobalRotation", &Transform::GlobalRotation)
		.method("GlobalRotationQuat", &Transform::GlobalRotationQuat)
		.method("GlobalScale", &Transform::GlobalScale)
		.method("GetParent", &Transform::GetParent)
		.method("GetPosition", &Transform::GetPosition)
		.method("GetRotation", &Transform::GetRotation)
		.method("GetRotationQuat", &Transform::GetRotationQuat)
		.method("GetScale", &Transform::GetScale)
		.method("GetForward", &Transform::GetForward)
		.method("GetUp", &Transform::GetUp)
		.method("GetRight", &Transform::GetRight)
		.method("SetInitialParent", &Transform::SetInitialParent)
		.method("SetParent", &Transform::SetParent)
		.method("SetPosition", static_cast<void(Transform::*)(const Vector3&)>(&Transform::SetPosition))
		.method("SetPosition", static_cast<void(Transform::*)(float, float, float)>(&Transform::SetPosition))
		.method("SetRotation", static_cast<void(Transform::*)(const Euler&)>(&Transform::SetRotation))
		.method("SetRotation", static_cast<void(Transform::*)(float, float, float)>(&Transform::SetRotation))
		.method("SetRotation", static_cast<void(Transform::*)(const Matrix3&)>(&Transform::SetRotation))
		.method("SetRotation", static_cast<void(Transform::*)(const Quaternion&)>(&Transform::SetRotation))
		.method("SetScale", static_cast<void(Transform::*)(const Vector3&)>(&Transform::SetScale))
		.method("SetScale", static_cast<void(Transform::*)(float, float, float)>(&Transform::SetScale))
		.method("SetScale", static_cast<void(Transform::*)(float)>(&Transform::SetScale));
}
#pragma warning( pop )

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

void Transform::Translate(float x_, float y_, float z_){
	Translate(Vector3(x_, y_, z_));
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

void Transform::SetInitialParent(Transform* parent_){
	parent = parent_;
}

void Transform::SetParent(Transform* parent_){
	parent = parent_;
	if(parent != nullptr){
		SetPosition(GlobalPosition() - parent->GlobalPosition()); //This makes sure we keep our global position when we attach to the parent
	}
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