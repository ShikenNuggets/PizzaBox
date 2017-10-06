#include "RenderEngine.h"

#include "../Core/Scene.h"
#include "../Core/SceneManager.h"
#include "../Core/GameManager.h"
#include "../Graphics/MeshRender.h"

using namespace Vault;

//Initialize Static Variables Here
Window* RenderEngine::window = nullptr;
Camera* RenderEngine::mainCamera = nullptr;
Shader* RenderEngine::shader = nullptr;
float RenderEngine::screenWidth = 800;
float RenderEngine::screenHeight = 600;

bool RenderEngine::Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_){
	screenWidth = static_cast<float>(screenWidth_);
	screenHeight = static_cast<float>(screenHeight_);

	//Create and initialize a Window
	window = new Window(GameManager::Name(), screenWidth, screenHeight);
	if(window->Initialize() == false){
		std::cout << "Error: Window could not be initialized!" << std::endl;
		return false;
	}

	glFrontFace(GL_CW);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_DEPTH_CLAMP);
	glEnable(GL_TEXTURE_2D);
	glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
	
	mainCamera = new Camera(Vector3(0.0f, 0.0f, 35.0f), Vector2(screenWidth, screenHeight));

	shader = new Shader("Resources/Shaders/phongVert.glsl", "Resources/Shaders/phongFrag.glsl", 
		3, 0, "vVertex", 1, "vNormal", 2, "texCoords");

	return true;
}

void RenderEngine::Destroy(){
	if(window != nullptr){
		window->Destroy();
		delete window;
		window = nullptr;
	}
}

void RenderEngine::Render(){
	ClearScreen();

	Scene* currentScene = SceneManager::CurrentScene();

	std::vector<MeshRender*> mrList = std::vector<MeshRender*>();

	for(GameObject* go : currentScene->gameObjectList){
		mrList = go->GetComponentsInFamily<MeshRender>();

		for(MeshRender* mr : mrList){
			mr->Render(shader);
		}
	}

	//Render the rendered frame to the window
	window->UpdateWindow();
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