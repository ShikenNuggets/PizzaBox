#include "Camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace Vault;

//World up will always be (0, 1, 0)
const Vector3 Camera::worldUpVector = Vector3(0.0f, 1.0f, 0.0f);

Camera::Camera(const Vector3& position_, const Vector2& screenSize_)
	: position(position_), perspective(Matrix4()), orthographic(Matrix4()), fieldOfView(45.0f),
	yaw(-90.0f), pitch(0.0f), forwardVector(Vector3(0.0f, 0.0f, -1.0f)), upVector(worldUpVector), rightVector(Vector3()),
	screenSize(screenSize_), nearPlane(0.1f), farPlane(100.0f), projectionMatrix(Matrix4()){

	perspective = MatrixMath::Perspective(fieldOfView, (screenSize.x / screenSize.y), nearPlane, farPlane);
	orthographic = MatrixMath::Orthographic(0.0f, screenSize.x, 0.0f, screenSize.y, -1.0f, 1.0f);

	float aspect = screenSize.x / screenSize.y;
	//projectionMatrix = MatrixMath::Orthographic(-10.0f, 10.0f * aspect, -10.0f, 10.0f, -10.0f, 10.0f);
	//projectionMatrix = MatrixMath::Perspective(60.0f, aspect, 0.1f, 100.0f);
	projectionMatrix = perspective;
	UpdateCameraVectors();
}

Camera::~Camera(){}

void Camera::SetPosition(const Vector3& position_){
	position = position_;
	UpdateCameraVectors();
}

void Camera::SetRotation(const GLfloat yaw_, const GLfloat pitch_){
	yaw = yaw_;
	pitch = pitch_;
	UpdateCameraVectors();
}

Matrix4& Camera::GetProjectionMatrix(){
	return projectionMatrix;
}

Matrix4 Camera::GetViewMatrix() const{
	return MatrixMath::LookAt(position, position + forwardVector, upVector);
}

Matrix4 Camera::GetPerspective() const{
	return perspective;
}

Matrix4 Camera::GetOrthographic() const{
	return orthographic;
}

void Camera::UpdateCameraVectors(){
	//Since we pass in the yaw and pitch as degress (because it's easier for us
	//to visualize in degreed), we need to call glm::radians to convert to radians
	//since everything in code is done in radians
	forwardVector.x = cos(VaultMath::ConvertToRadians(yaw)) * cos(VaultMath::ConvertToRadians(pitch));
	forwardVector.y = sin(VaultMath::ConvertToRadians(pitch));
	forwardVector.z = sin(VaultMath::ConvertToRadians(yaw)) * cos(VaultMath::ConvertToRadians(pitch));

	//Normalize these vectors since the right and up vectors are only direction
	//i.e. we don't want them to have a magnitude greater/less than 1
	rightVector = VaultMath::normalize(VaultMath::cross(forwardVector, worldUpVector));
	upVector = VaultMath::normalize(VaultMath::cross(rightVector, forwardVector));
}