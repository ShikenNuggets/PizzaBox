#include "Camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace Vault;

Camera::Camera(const Vector2& screenSize_)
	:perspective(Matrix4()), orthographic(Matrix4()), fieldOfView(45.0f),
	yaw(-90.0f), pitch(0.0f),screenSize(screenSize_), nearPlane(0.1f), farPlane(100.0f), projectionMatrix(Matrix4()) {

	perspective = MatrixMath::Perspective(fieldOfView, (screenSize.x / screenSize.y), nearPlane, farPlane);
	orthographic = MatrixMath::Orthographic(0.0f, screenSize.x, 0.0f, screenSize.y, -100.0f, 100.0f);

	float aspect = screenSize.x / screenSize.y;
	//projectionMatrix = MatrixMath::Orthographic(-10.0f, 10.0f * aspect, -10.0f, 10.0f, -10.0f, 10.0f);
	//projectionMatrix = MatrixMath::Perspective(60.0f, aspect, 0.1f, 100.0f);
	projectionMatrix = perspective;
	
}
bool Camera::Initialize(GameObject* go) {
	gameObject = go;
	position = gameObject->GetTransform()->GetPosition();
	UpdateCameraVectors();
	return true;
}
void Camera::Destroy() {
	gameObject = nullptr;
}
Camera::~Camera(){}

Matrix4& Camera::GetProjectionMatrix(){
	return projectionMatrix;
}

Matrix4 Camera::GetViewMatrix() const{
	return MatrixMath::LookAt(gameObject->GetTransform()->GetPosition(), 
							  gameObject->GetTransform()->GetPosition() + gameObject->GetTransform()->GetForward(), 
							  gameObject->GetTransform()->GetUp());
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
	gameObject->GetTransform()->SetForward(cos(VaultMath::ConvertToRadians(yaw)) * cos(VaultMath::ConvertToRadians(pitch)), 
										   sin(VaultMath::ConvertToRadians(pitch)), 
										   sin(VaultMath::ConvertToRadians(yaw)) * cos(VaultMath::ConvertToRadians(pitch)));

	//Normalize these vectors since the right and up vectors are only direction
	//i.e. we don't want them to have a magnitude greater/less than 1
	gameObject->GetTransform()->SetRight(VaultMath::normalize(VaultMath::cross(gameObject->GetTransform()->GetForward(), gameObject->GetTransform()->GetUp())));
	gameObject->GetTransform()->SetUp(VaultMath::normalize(VaultMath::cross(gameObject->GetTransform()->GetRight(), gameObject->GetTransform()->GetForward())));
}