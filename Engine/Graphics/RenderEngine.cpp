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
	//Create and initialize a Window
	window = new Window(GameManager::Name(), screenWidth_, screenHeight_);
	if(window->Initialize() == false){
		Debug::LogError("Window could not be initialized!");
		return false;
	}

	screenSize = Vector2(static_cast<float>(screenWidth_), static_cast<float>(screenHeight_));
	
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
	//shader = new Shader("Resources/Shaders/phongVert.glsl", "Resources/Shaders/phongFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "texCoords");
	shader = new Shader("Resources/Shaders/textureVert.glsl", "Resources/Shaders/textureFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "vTexture");

	return true;
}

void RenderEngine::Destroy(){
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_DEPTH_CLAMP);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);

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

	//Try to find a camera in the scene
	Camera* mainCamera = SceneManager::CurrentScene()->GetComponentInScene<Camera>();
	//If we didn't find one then don't bother rendering anything
	if(mainCamera == nullptr){
		return;
	}
	//Loop through all MeshRender's in the scene and render them (if they're enabled)
	std::vector<MeshRender*> mrList = SceneManager::CurrentScene()->GetComponentsInScene<MeshRender>();
	for(MeshRender* mr : mrList){
		if(mr->GetEnable()){
			mr->Render(shader, mainCamera);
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