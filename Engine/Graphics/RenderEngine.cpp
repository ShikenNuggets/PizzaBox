#include "RenderEngine.h"
#include "../Core/Scene.h"
#include "../Core/SceneManager.h"

using namespace Vault;

RenderEngine* RenderEngine::instance = nullptr;
Camera* RenderEngine::mainCamera = nullptr;

//Requires you to input the screen size
RenderEngine::RenderEngine(float screenW, float screenH) : screenWidth(screenW), screenHeight(screenH){
}

RenderEngine::~RenderEngine(){
}

bool RenderEngine::Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_){
	instance = new RenderEngine(static_cast<float>(screenWidth_), static_cast<float>(screenHeight_));

	glFrontFace(GL_CW);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_DEPTH_CLAMP);
	glEnable(GL_TEXTURE_2D);
	glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
	
	mainCamera = new Camera(Vector3(0.0f, -5.0f, -20.0f), Vector2(instance->screenWidth, instance->screenHeight));

	instance->shader = new Shader("Engine/Shaders/phongVert.glsl", "Engine/Shaders/phongFrag.glsl", 
		3, 0, "vVertex", 1, "vNormal", 2, "texCoords");

	return true;
}

void RenderEngine::Destroy(){
}

void RenderEngine::Render(){
	ClearScreen();

	Scene* currentScene = SceneManager::CurrentScene();
	
	for(unsigned int i = 0; i < currentScene->gameObjectList.size(); i++){
		currentScene->gameObjectList[i]->Render(instance->shader);
	}
}

void RenderEngine::ClearScreen(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void RenderEngine::SetTexture(bool enabled){
	if(enabled){
		glEnable(GL_TEXTURE_2D);
	}else{
		glDisable(GL_TEXTURE_2D);
	}
}

void RenderEngine::UnbindTexture(){
	glBindTexture(GL_TEXTURE_2D, 0);
}

void RenderEngine::SetClearColor(Vector3 color){
	glClearColor(color.x, color.y, color.z, 1.0f);
}

Camera* RenderEngine::GetMainCamera(){
	return mainCamera;
}

void RenderEngine::SetMainCamera(Camera* mainCamera_){
	mainCamera = mainCamera_;
}