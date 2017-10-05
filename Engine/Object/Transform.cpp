#include "Transform.h"

using namespace Vault;

Transform::Transform(Vector3 pos, Vector3 rot, Vector3 scale) : position(pos), rotation(rot), scale(scale), angle(0.0f){
}

Transform::~Transform(){}

//TODO - Needs to finish rotation matrix before this method works
Matrix4 Transform::GetTransformation(){
	//Translation Matrix
	positionMatrix = Matrix4(	1.0f, 0.0f, 0.0f, 0.0f,
								0.0f, 1.0f, 0.0f, 0.0f,
								0.0f, 0.0f, 1.0f, 0.0f,
								position.x, position.y, position.z, 1.0f);

	//Rotation Matrix														
	if(rotation == Vector3(0.0f, 0.0f, 0.0f)){
		rotationMatrix = InitIdentity();
	}else{
		rotationMatrix = InitRotationM();
	}

	//Scale Matrix
	scaleMatrix = Matrix4(	scale.x, 0.0f, 0.0f, 0.0f,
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