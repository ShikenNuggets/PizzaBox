#include "Camera.h"

#include "RenderEngine.h"

using namespace PizzaBox;

Camera::Camera() : Component(), perspective(Matrix4()), orthographic(Matrix4()), fieldOfView(45.0f),
	nearPlane(0.1f), farPlane(1000.0f), projectionMatrix(perspective), renderMode(RenderMode::Perspective), viewportRect(ViewportRect::fullScreen){
	Reset();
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

void Camera::Reset(){
	float aspect = static_cast<float>(RenderEngine::ScreenSize().x * viewportRect.width) / static_cast<float>(RenderEngine::ScreenSize().y * viewportRect.height);
	perspective = MatrixMath::Perspective(fieldOfView, aspect, nearPlane, farPlane);
	orthographic = MatrixMath::Orthographic(-10.0f, 10.0f * aspect, -10.0f, 10.0f / aspect, -100.0f, 100.0f);
	SetRenderMode(renderMode);
}

Matrix4& Camera::GetProjectionMatrix() const{
	return projectionMatrix;
}

Matrix4 Camera::GetViewMatrix() const{
	Euler rot = -gameObject->GetTransform()->GlobalRotation();

	Matrix4 viewMatrix = Matrix4::Identity();
	viewMatrix *= MatrixMath::Rotate(rot.y, Vector3(0.0f, 1.0f, 0.0f));
	viewMatrix *= MatrixMath::Rotate(rot.x, Vector3(1.0f, 0.0f, 0.0f));
	viewMatrix *= MatrixMath::Rotate(rot.z, Vector3(0.0f, 0.0f, 1.0f));
	viewMatrix *= MatrixMath::Translate(-gameObject->GetTransform()->GlobalPosition());
	return viewMatrix;

	//The old way
	//This REALLY doesn't work for some reason
	/*return MatrixMath::LookAt(gameObject->GetTransform()->GlobalPosition(),
							  gameObject->GetTransform()->GlobalPosition() + gameObject->GetTransform()->GetForward(), 
							  gameObject->GetTransform()->GetUp());*/
}

Matrix4 Camera::GetPerspective() const{
	return perspective;
}

Matrix4 Camera::GetOrthographic() const{
	return orthographic;
}

ViewportRect Camera::GetViewportRect() const{
	return viewportRect;
}

void Camera::SetRenderMode(const RenderMode switchMode){
	renderMode = switchMode;
	if(renderMode == RenderMode::Orthographic){
		projectionMatrix = orthographic;
	}else if(renderMode == RenderMode::Perspective){
		projectionMatrix = perspective;
	}
}

void Camera::SetViewportRect(const ViewportRect& vr_){
	viewportRect = vr_;
	Reset();
}

void Camera::SetFOV(float fov_) {
	fieldOfView = fov_;
	Reset();
}
