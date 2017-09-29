#include "RenderEngine.h"
#include "../Core/Scene.h"
#include "../Core/SceneManager.h"

using namespace Vault;
Camera* RenderEngine::mainCamera = nullptr;
///Requires you to input the screen sizes
RenderEngine::RenderEngine(float screenW, float screenH) : screenWidth(screenW),screenHight(screenH){
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

	glFrontFace(GL_CW);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_DEPTH_CLAMP);
	glEnable(GL_TEXTURE_2D);
	
	mainCamera = new Camera(Vector3(10.0f,-10.0f,-15.0f), Vector2(screenWidth, screenHight));
	mainCamera->SetRotation(90.0f,0.0f);
}
RenderEngine::~RenderEngine() {

}
bool RenderEngine::Initialize() {
	glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
	
	shader = new Shader("Engine/Shaders/phongVert.glsl", "Engine/Shaders/phongFrag.glsl", 
		3, 0, "vVertex", 1, "vNormal", 2, "texCoords");
	return true;
}

void RenderEngine::Render() {
	ClearScreen();

	Scene* currentScene = SceneManager::CurrentScene();
	
	for(unsigned int i = 0; i < currentScene->gameObjectList.size(); i++){
		currentScene->gameObjectList[i]->Render(shader);
	}
	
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

Camera* RenderEngine::GetMainCamera() {
	return mainCamera;
}
void RenderEngine::SetMainCamera(Camera* mainCamera_) {
	mainCamera = mainCamera_;
}