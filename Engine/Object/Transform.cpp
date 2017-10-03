#include "Transform.h"
#include "GameObject.h"

using namespace Vault;

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : position(pos), rotation(rot), scale(scale), angle(0.0f) {
	if (pos == nullptr) {
		position = Vector3();
	}
	if (rot == nullptr) {
		rotation = Vector3();
	}
	if (scale == nullptr) {
		scale = Vector3(1.0f, 1.0f, 1.0f);
	}
}
Transform::~Transform() {}

//Needs to finish rotation matrix before this method works
Matrix4 Transform::GetTransformation() {
		//Translation Matrix
		postionMatrix = Matrix4(1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			position.x, position.y, position.z, 1.0f);
		//Rotation Matrix														
		if (rotation == Vector3(0.0f, 0.0f, 0.0f))
			rotationMatrix = InitIdentity();
		else
			rotationMatrix = InitRotationM();
		//Scale Matrix
		scaleMatrix = Matrix4(scale.x, 0.0f, 0.0f, 0.0f,
			0.0f, scale.y, 0.0f, 0.0f,
			0.0f, 0.0f, scale.z, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);
		return (postionMatrix * (rotationMatrix * scaleMatrix));
}
Vector3 Transform::GetPosition() {
	return position;
}
void Transform::SetPosition(Vector3 postion_) {
	position = postion_;
}
void Transform::SetPosition(float x, float y, float z) {
	position = Vector3(x, y, z);
}

Vector3 Transform::GetRotation() {
	return rotation;
}
void Transform::SetRotation(float angle_, Vector3 rotation_) {
	rotation = rotation_;
	angle = angle_;
}
void Transform::SetRotation(float angle_, float x, float y, float z) {
	rotation = Vector3(x, y, z);
	angle = angle_;
}

Vector3 Transform::GetScale() {
	return scale;
}
void Transform::SetScale(Vector3 scale_) {
	scale = scale_;
}
void Transform::SetScale(float x, float y, float z) {
	scale = Vector3(x, y, z);
}
Matrix4 Transform::InitRotationM() {
	Matrix4 RotM = Matrix4();
	Matrix4 m = MatrixMath::Rotate(RotM, angle, rotation);
	return m;
}
Matrix4 Transform::InitIdentity() {
	Matrix4 m = Matrix4(
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
	return m;
}