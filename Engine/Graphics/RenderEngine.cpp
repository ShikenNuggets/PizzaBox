#include "RenderEngine.h"

#include "../Core/SceneManager.h"
#include "../Graphics/MeshRender.h"
#include "../Graphics/Text/TextRender.h"
#include "../Graphics/Camera.h"
#include "../Core/GameManager.h"

using namespace Vault;

//Initialize static variables here
Window* RenderEngine::window = nullptr;
ScreenCoordinate RenderEngine::screenSize = ScreenCoordinate(800, 600);

bool RenderEngine::Initialize(const ScreenCoordinate& sc){
	screenSize = sc;

	//Create and initialize a Window
	window = new Window(GameManager::Name(), screenSize);
	if(window->Initialize() == false){
		Debug::LogError("Window could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	//Set OpenGL stuff
	glFrontFace(GL_CCW);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_DEPTH_CLAMP);
	glEnable(GL_TEXTURE_2D);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	SetClearColor(Color::Black);

	//Set the clear color to dark gray if we're in the Debug configuration
	#ifdef _DEBUG
	SetClearColor(Color::DarkGray);
	#endif //_DEBUG

	return true;
}

bool RenderEngine::Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_){
	return Initialize(ScreenCoordinate(screenWidth_, screenHeight_));
}

void RenderEngine::Destroy(){
	//I'm not sure if or how many of these disables are necessary
	glDisable(GL_BLEND);
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_DEPTH_CLAMP);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);

	if(window != nullptr){
		window->Destroy();
		delete window;
		window = nullptr;
	}
}

void RenderEngine::Render(){
	ClearScreen();

	//TODO - Support for rendering multiple cameras at the same time
	//Try to find a camera in the scene
	Camera* mainCamera = SceneManager::CurrentScene()->GetComponentInScene<Camera>();
	//If we didn't find one or if the one we found is disabled then don't bother rendering anything
	if(mainCamera == nullptr || !mainCamera->GetEnable()){
		return;
	}

	//Loop through all MeshRender's in the scene and render them (if they're enabled)
	std::vector<MeshRender*> mrList = SceneManager::CurrentScene()->GetComponentsInScene<MeshRender>();
	for(MeshRender* mr : mrList){
		if(mr->GetEnable()){
			mr->Render(mainCamera);
		}
	}

	//Clear the depth buffer before drawing text
	//This guarantees that text will always be visible no matter how close anything else is to the camera
	glClear(GL_DEPTH_BUFFER_BIT);
	//Loop through all TextRender components in the scene and render them if they're enabled
	std::vector<TextRender*> trList = SceneManager::CurrentScene()->GetComponentsInScene<TextRender>();
	for(TextRender* tr : trList){
		if(tr->GetEnable()){
			tr->Render(mainCamera);
		}
	}

	//Update the window to show the new rendered frame
	window->UpdateWindow();
}

ScreenCoordinate RenderEngine::ScreenSize(){
	return screenSize;
}
void RenderEngine::OnResize(const int w_, const int h_) {
	screenSize = ScreenCoordinate(w_, h_);
	window->SetWindowSize(w_, h_);
	glViewport(0, 0, window->GetWidth(), window->GetHeight());
	SceneManager::CurrentScene()->GetComponentInScene<Camera>()->Reset();
}
void RenderEngine::ClearScreen(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void RenderEngine::SetClearColor(Color color){
	glClearColor(color.r, color.g, color.b, color.a);
}