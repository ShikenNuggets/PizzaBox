#include "Camera.h"

using namespace Vault;

Camera::Camera(){	//this is just here so the program will stop annoying me
	position = Vector3();
	screenSize = Vector2();
}

Camera::Camera(Vector3 position_, Vector2 screenSize_)
	:position(Vector3()), perspective(Matrix4()), orthographic(Matrix4()), fieldOfView(0.0f),
	yaw(90.0f), pitch(0.0f), forwardVector(Vector3()), upVector(Vector3()), rightVector(Vector3()),
	worldUpVector(Vector3()), screenSize(Vector2()), nearPlane(0.0f), farPlane(0.0f){

	position = position_;
	screenSize = screenSize_;

	//45 degress is usually a golden angle for field of view
	fieldOfView = 45.0f;
	//Make camera look into the screen
	forwardVector = Vector3(0.0f, 0.0f, -1.0f);
	//World up should always be (0, 1, 0)
	worldUpVector = Vector3(0.0f, 1.0f, 0.0f);
	//Setting the camera's up vector to equal the world's up
	upVector = worldUpVector;

	nearPlane = 2.0f;
	farPlane = 50.0f;

	perspective = MatrixMath::Perspective(fieldOfView, screenSize.x / screenSize.y, nearPlane, farPlane);
	orthographic = MatrixMath::Orthographic(0.0f, screenSize.x, 0.0f, screenSize.y, -1.0f, 1.0f);

	float aspect = float(screenSize_.x) / float(screenSize_.y);
	projectionMatrix = MatrixMath::Orthographic(0.0f, 20.0f * aspect, 0.0f, 20.0f, 0.0f, 20.0f);
	UpdateCameraVectors();
}

Camera::~Camera(){}

void Camera::SetPosition(Vector3 position_){
	position = position_;
	UpdateCameraVectors();
}

void Camera::SetRotation(GLfloat yaw_, GLfloat pitch_){
	yaw = yaw_;
	pitch = pitch_;
	UpdateCameraVectors();
}
Matrix4&  Camera::getProjectionMatrix()
{
	return projectionMatrix;
}

Matrix4 Camera::GetViewMatrix() const{
	return MatrixMath::lookAt(position, position + forwardVector, upVector);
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