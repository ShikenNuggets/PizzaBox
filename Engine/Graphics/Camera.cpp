#include "Camera.h"

#include "RenderEngine.h"

using namespace Vault;

Camera::Camera() : Component(), perspective(Matrix4()), orthographic(Matrix4()), fieldOfView(45.0f),
	nearPlane(0.1f), farPlane(1000.0f), projectionMatrix(Matrix4()), renderMode(RenderMode::Perspective){

	float aspect = static_cast<float>(RenderEngine::ScreenSize().x) / static_cast<float>(RenderEngine::ScreenSize().y);
	perspective = MatrixMath::Perspective(fieldOfView, aspect, nearPlane, farPlane);
	orthographic = MatrixMath::Orthographic(-10.0f, 10.0f * aspect, -10.0f, 10.0f, -100.0f, 100.0f);
	
	SetRenderMode(renderMode);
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

void Camera::Reset(int w, int h) {

}

Matrix4& Camera::GetProjectionMatrix(){
	return projectionMatrix;
}

Matrix4 Camera::GetViewMatrix() const{
	return MatrixMath::LookAt(gameObject->GetTransform()->GlobalPosition(),
							  gameObject->GetTransform()->GlobalPosition() + gameObject->GetTransform()->GetForward(), 
							  gameObject->GetTransform()->GetUp());
}

Matrix4 Camera::GetPerspective() const{
	return perspective;
}

Matrix4 Camera::GetOrthographic() const{
	return orthographic;
}

void Camera::SetRenderMode(const RenderMode switchMode){
	renderMode = switchMode;
	if(renderMode == RenderMode::Orthographic){
		projectionMatrix = orthographic;
	}else if(renderMode == RenderMode::Perspective){
		projectionMatrix = perspective;
	}
}