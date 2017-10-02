#include "Transform.h"

using namespace Vault;

//TODO
//Needs to finish rotation matrix before this method works
Matrix4 Transform::GetTransformation(){
	return MatrixMath::Translate(position);

	/*
	//Translation Matrix
	Matrix4 postionMatrix = Matrix4(1.0f, 0.0f, 0.0f, 0.0f,
									0.0f, 1.0f, 0.0f, 0.0f, 
									0.0f, 0.0f, 1.0f, 0.0f,
									position.x, position.y, position.z, 1.0f);
	//Rotation Matrix														Not The correct one yet
	Matrix4 rotationMatrix = Matrix4(1.0f, 0.0f, 0.0f, 0.0f,
									 0.0f, 1.0f, 0.0f, 0.0f,
									 0.0f, 0.0f, 1.0f, 0.0f,
									 rotation.x, rotation.y, rotation.z, 1.0f);
	//Scale Matrix														
	Matrix4 scaleMatrix = Matrix4(scale.x, 0.0f, 0.0f, 0.0f,
								  0.0f, scale.y, 0.0f, 0.0f,
								  0.0f, 0.0f, scale.z, 0.0f,
								  0.0f, 0.0f, 0.0f, 1.0f);
	return (postionMatrix * ( rotationMatrix * scaleMatrix ));
	*/
}
Vector3 Transform::GetPosition() {
	return position;
}
void Transform::SetPosition(Vector3 postion_) {
	position = postion_;
}
void Transform::SetPosition(float x, float y, float z) {
	position = Vector3(x,y,z);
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
