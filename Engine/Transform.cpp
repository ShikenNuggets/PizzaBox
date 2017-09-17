#include "Transform.h"

using namespace Vault;


//Needs to finish rotation matrix before this method works
Matrix4 Transform::GetTransformation() {
	//Translation Matrix
	Matrix4 translationMatrix = Matrix4(1.0f, 0.0f, 0.0f, 0.0f,
										0.0f, 1.0f, 0.0f, 0.0f, 
										0.0f, 0.0f, 1.0f, 0.0f,
										translation.x, translation.y, translation.z, 1.0f);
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
	return (translationMatrix * ( rotationMatrix * scaleMatrix ));
}
Vector3 Transform::GetTranslation() {
	return translation;
}
void Transform::SetTranslation(Vector3 translation_) {
	translation = translation_;
}
void Transform::SetTranslation(float x, float y, float z) { 
	translation = Vector3(x,y,z);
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
