#include "Camera.h"

#include "RenderEngine.h"

using namespace Vault;

Vector3 const Camera::worldUpVector = Vector3(0.0f, 1.0f, 0.0f);

Camera::Camera() : Component(), perspective(Matrix4()), orthographic(Matrix4()), fieldOfView(45.0f),
	nearPlane(0.1f), farPlane(1000.0f), projectionMatrix(Matrix4()), renderMode(RenderMode::Perspective){

	float aspect = RenderEngine::ScreenSize().x / RenderEngine::ScreenSize().y;
	perspective = MatrixMath::Perspective(fieldOfView, aspect, nearPlane, farPlane);
	orthographic = MatrixMath::Orthographic(-10.0f, 10.0f * aspect, -10.0f, 10.0f, -100.0f, 100.0f);
	
	projectionMatrix = perspective;
}

Camera::~Camera(){}

bool Camera::Initialize(GameObject* go_){
	//Make sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;
	return true;
}

void Camera::Destroy(){
	gameObject = nullptr;
}

Matrix4& Camera::GetProjectionMatrix(){
	return projectionMatrix;
}

Matrix4 Camera::GetViewMatrix() const{
	gameObject->GetTransform()->GetTransformation();
	std::cout << "Camera Vetor" << std::endl;
	std::cout << "Position: " << gameObject->GetTransform()->GetPosition().ToString() << std::endl;
	std::cout << "Forward: " << gameObject->GetTransform()->GetForward().ToString() << std::endl;
	std::cout << "Right:   " << gameObject->GetTransform()->GetRight().ToString() << std::endl;
	std::cout << "Up:      " << gameObject->GetTransform()->GetUp().ToString()<< "\n" << std::endl;
	std::cout << "--------------------------------------------" << std::endl;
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

void Camera::SetRenderMode(RenderMode switchMode) {
	renderMode = switchMode;
	if(renderMode == RenderMode::Orthographic){
		projectionMatrix = orthographic;
	}else if(renderMode == RenderMode::Perspective){
		projectionMatrix = perspective;
	}
}