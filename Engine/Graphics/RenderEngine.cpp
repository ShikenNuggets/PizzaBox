#include "RenderEngine.h"

#include "../Core/SceneManager.h"
#include "../Graphics/MeshRender.h"
#include "../Graphics/Camera.h"
#include "../Core/GameManager.h"

using namespace Vault;

//Initialize static variables here
Window* RenderEngine::window = nullptr;
Shader* RenderEngine::shader = nullptr;
Vector2 RenderEngine::screenSize = Vector2(800.0f, 600.0f);

bool RenderEngine::Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_){
	screenSize = Vector2(static_cast<float>(screenWidth_), static_cast<float>(screenHeight_));

	//Create and initialize a Window
	window = new Window(GameManager::Name(), screenWidth_, screenHeight_);
	if(window->Initialize() == false){
		Debug::LogError("Window could not be initialized!");
		return false;
	}
	
	//Set OpenGL stuff
	glFrontFace(GL_CCW);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_DEPTH_CLAMP);
	glEnable(GL_TEXTURE_2D);

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	//Set the clear color to gray if we're in the Debug configuration
	#ifdef _DEBUG
	glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
	#endif //_DEBUG

	//Create the shader
	shader = new Shader("Resources/Shaders/phongVert.glsl", "Resources/Shaders/phongFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "texCoords");

	return true;
}

void RenderEngine::Destroy(){
	if(shader != nullptr){
		delete shader;
		shader = nullptr;
	}

	if(window != nullptr){
		window->Destroy();
		delete window;
		window = nullptr;
	}
}

void RenderEngine::Render(){
	ClearScreen();

	Scene* currentScene = SceneManager::CurrentScene();
	std::vector<Camera*> tmpCams = std::vector<Camera*>();
	Camera* mainCamera = nullptr;

	//Search every object in the scene for a Camera component
	for(GameObject* go : currentScene->gameObjectList){
		tmpCams = go->GetComponentsInFamily<Camera>();

		for(Camera* cam : tmpCams){
			if(cam->GetEnable()){
				mainCamera = cam;	
			}
		}

		//Stop looking as soon as we find one
		if(mainCamera != nullptr){
			break;
		}
	}

	//If we didn't find any camera's then don't try rendering anything
	if(mainCamera == nullptr){
		return;
	}

	//Loop through all MeshRender's in the scene and render them
	std::vector<MeshRender*> mrList = std::vector<MeshRender*>();

	for(GameObject* go : currentScene->gameObjectList){
		mrList = go->GetComponentsInFamily<MeshRender>();

		for(MeshRender* mr : mrList){
			if(mr->GetEnable()){
				mr->Render(shader, mainCamera);
			}
		}
	}

	//Update the window to show the new rendered frame
	window->UpdateWindow();
}

Vector2 RenderEngine::ScreenSize(){
	return screenSize;
}

void RenderEngine::ClearScreen(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void RenderEngine::SetClearColor(Vector4 color){
	glClearColor(color.x, color.y, color.z, color.w);
}

/*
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
*/