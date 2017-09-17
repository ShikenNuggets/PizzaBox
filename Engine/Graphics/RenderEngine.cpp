#include "RenderEngine.h"
using namespace Vault;

///Requires you to input the screen sizes
RenderEngine::RenderEngine() {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

	glFrontFace(GL_CW);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_DEPTH_CLAMP);
	glEnable(GL_TEXTURE_2D);

	mainCamera = Camera();
}
RenderEngine::~RenderEngine() {

}
bool RenderEngine::Initialize() {

	return 0;
}

void RenderEngine::Render(/*GameObject* object*/) {
	ClearScreen();
	//object.Render(/*shader.GetInstance*/);
}
void RenderEngine::ClearScreen() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void RenderEngine::SetTexture(bool enabled) {
	if (enabled)
		glEnable(GL_TEXTURE_2D);
	else
		glDisable(GL_TEXTURE_2D);
}
void RenderEngine::UnbindTexture() {
	glBindTexture(GL_TEXTURE_2D, 0);
}
void RenderEngine::SetClearColor(Vector3 color) {
	glClearColor(color.x, color.y, color.z, 1.0f);
}
void RenderEngine::Destroy() {

}

Camera RenderEngine::GetMainCamera() {
	return mainCamera;
}
void RenderEngine::SetMainCamera(Camera mainCamera_) {
	mainCamera = mainCamera_;
}