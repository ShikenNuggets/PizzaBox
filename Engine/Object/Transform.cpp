#include "Transform.h"

using namespace Vault;

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : position(pos), rotation(rot), scale(scale) {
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
	//Matrix4 m = MatrixMath::Translate(position);
	//return m;
	
	//Translation Matrix
	Matrix4 postionMatrix = Matrix4(1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	position.x, position.y, position.z, 1.0f);
	//Rotation Matrix														Not The correct one yet
	Matrix4 rotationMatrix = initRotationM();
	//Scale Matrix
	Matrix4 scaleMatrix = Matrix4(scale.x, 0.0f, 0.0f, 0.0f,
	0.0f, scale.y, 0.0f, 0.0f,
	0.0f, 0.0f, scale.z, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f);
	return (postionMatrix * ( rotationMatrix * scaleMatrix ));
	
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
void Transform::SetRotation(Vector3 rotation_) {
	rotation = rotation_;
}
void Transform::SetRotation(float x, float y, float z) {
	rotation = Vector3(x, y, z);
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
Matrix4 Transform::initRotationM() {
	Matrix4 rz = Matrix4();
	Matrix4 ry = Matrix4();
	Matrix4 rx = Matrix4();

	float x = VaultMath::ConvertToRadians(rotation.x);
	float y = VaultMath::ConvertToRadians(rotation.y);
	float z = VaultMath::ConvertToRadians(rotation.z);

	rz[0] = cos(z);	rz[1] = -sin(z);	rz[2] = 0;	rz[3] = 0;
	rz[4] = sin(z);	rz[5] = cos(z);	rz[6] = 0;	rz[7] = 0;
	rz[8] = 0;	rz[9] = 0;	rz[10] = 1;	rz[11] = 0;
	rz[12] = 0;	rz[13] = 0;	rz[14] = 0;	rz[15] = 1;

	rx[0] = 1;	rx[1] = 0;	rx[2] = 0;	rx[3] = 0;
	rx[4] = 0;	rx[5] = cos(x);	rx[6] = -sin(x);	rx[7] = 0;
	rx[8] = 0;	rx[9] = sin(x);	rx[10] = cos(x);	rx[11] = 0;
	rx[12] = 0;	rx[13] = 0;	rx[14] = 0;	rx[15] = 1;

	ry[0] = cos(y);	ry[1] = 0;	ry[2] = -sin(y);	ry[3] = 0;
	ry[4] = 0;	ry[5] = 1;	ry[6] = 0;	ry[7] = 0;
	ry[8] = sin(y);	ry[9] = 0;	ry[10] = cos(y);	ry[11] = 0;
	ry[12] = 0;	ry[13] = 0;	ry[14] = 0;	ry[15] = 1;
	return(rz * (ry * rx));
}