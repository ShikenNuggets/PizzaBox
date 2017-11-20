#include "Camera.h"

#include "RenderEngine.h"

using namespace Vault;

Vector3 const Camera::worldUpVector = Vector3(0.0f, 1.0f, 0.0f);

Camera::Camera() : Component(), perspective(Matrix4()), orthographic(Matrix4()), fieldOfView(45.0f),
	yaw(-90.0f), pitch(0.0f), nearPlane(0.1f), farPlane(1000.0f), projectionMatrix(Matrix4()){

	float aspect = RenderEngine::ScreenSize().x / RenderEngine::ScreenSize().y;
	perspective = MatrixMath::Perspective(fieldOfView, aspect, nearPlane, farPlane);
	orthographic = MatrixMath::Orthographic(-10.0f, 10.0f * aspect, -10.0f, 10.0f, -100.0f, 100.0f);
	
	projectionMatrix = orthographic;
}

Camera::~Camera(){}

bool Camera::Initialize(GameObject* go_){
	//Make sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;
	UpdateCameraVectors();
	return true;
}

void Camera::Destroy(){
	gameObject = nullptr;
}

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

void Camera::SetRotation(GLfloat yaw_, GLfloat pitch_){
	yaw = yaw_;
	pitch = pitch_;
	UpdateCameraVectors();
}

void Camera::SetRenderMode(RenderMode switchMode) {
	renderMode = switchMode;
	if (renderMode == RenderMode::Orthographic && projectionMatrix != orthographic) {
		projectionMatrix = orthographic;
	}
	else if (renderMode == RenderMode::Perspective && projectionMatrix != perspective) {
		projectionMatrix = perspective;
	}
	UpdateCameraVectors();
}

void Camera::UpdateCameraVectors(){
	//Since we pass in the yaw and pitch as degress (because it's easier for us
	//to visualize in degreed), we need to convert to radians since everything in code is done in radians
	gameObject->GetTransform()->SetForward(cos(VaultMath::ConvertToRadians(yaw)) * cos(VaultMath::ConvertToRadians(pitch)), 
										   sin(VaultMath::ConvertToRadians(pitch)), 
										   sin(VaultMath::ConvertToRadians(yaw)) * cos(VaultMath::ConvertToRadians(pitch)));

	//Normalize these vectors since the right and up vectors are only direction
	//i.e. we don't want them to have a magnitude greater/less than 1
	gameObject->GetTransform()->SetRight(VaultMath::Normalize(VaultMath::Cross(gameObject->GetTransform()->GetForward(), worldUpVector)));
	gameObject->GetTransform()->SetUp(VaultMath::Normalize(VaultMath::Cross(gameObject->GetTransform()->GetRight(), gameObject->GetTransform()->GetForward())));
}