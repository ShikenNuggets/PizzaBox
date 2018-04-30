#include "RenderEngine.h"

#include <algorithm>

#include "../Core/SceneManager.h"
#include "../Graphics/MeshRender.h"
#include "../Graphics/Text/TextRender.h"
#include "../Graphics/Camera.h"
#include "../Core/GameManager.h"
#include "SkyComponents\SkyBox.h"

using namespace PizzaBox;

//Initialize static variables here
Window* RenderEngine::window = nullptr;
ScreenCoordinate RenderEngine::screenSize = ScreenCoordinate(800, 600);
GLuint RenderEngine::FBO = 0;
GLuint RenderEngine::ColorBuffer = 0;
GLuint RenderEngine::DepthBuffer = 0;

//bool RenderEngine::Initialize(const ScreenCoordinate& sc){
//	screenSize = sc;
//
//	//Create and initialize a Window
//	window = new Window(GameManager::Name(), screenSize);
//	if(window->Initialize() == false){
//		Debug::LogError("Window could not be initialized!", __FILE__, __LINE__);
//		return false;
//	}
//
//	//Set OpenGL stuff
//	glFrontFace(GL_CCW);
//	glCullFace(GL_BACK);
//	glEnable(GL_CULL_FACE);
//	glEnable(GL_DEPTH_TEST);
//	glEnable(GL_DEPTH_CLAMP);
//	glEnable(GL_TEXTURE_2D);
//
//	glEnable(GL_BLEND);
//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//	SetClearColor(Color::Black);
//	
//	//Set the clear color to dark gray if we're in the Debug configuration
//	#ifdef _DEBUG
//	SetClearColor(Color::DarkGray);
//	#endif //_DEBUG
//
//	return true;
//}

bool RenderEngine::Initialize(const ScreenCoordinate& sc) {
	screenSize = sc;

	//Create and initialize a Window
	window = new Window(GameManager::Name(), screenSize);
	if (window->Initialize() == false) {
		Debug::LogError("Window could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	//FBO setup
	glGenFramebuffers(1, &FBO);
	glGenTextures(1, &ColorBuffer);
	glGenRenderbuffers(1, &DepthBuffer); 
	glBindFramebuffer(GL_FRAMEBUFFER, FBO);

		//Color Buffer setup
		glBindTexture(GL_TEXTURE_2D, ColorBuffer);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, screenSize.x, screenSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ColorBuffer, 0);

		//Depth Buffer setup
		glBindRenderbuffer(GL_RENDERBUFFER, DepthBuffer);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y);
		glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, DepthBuffer);

		//Check that buffer has setup correctly
		CheckFBOStatus();
	//end of FBO setup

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
	 
	glBindTexture(GL_TEXTURE_2D, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, FBO);

	//Get all cameras and renderable components in the scene
	std::vector<Camera*> cameras = SceneManager::CurrentScene()->GetComponentsInScene<Camera>();
	std::vector<MeshRender*> mrList = SceneManager::CurrentScene()->GetComponentsInScene<MeshRender>();
	std::vector<TextRender*> trList = SceneManager::CurrentScene()->GetComponentsInScene<TextRender>();
	Sky* sky = SceneManager::CurrentScene()->sky;

	//Remove any disabled components since we don't need to do anything with them
	cameras.erase(std::remove_if(cameras.begin(), cameras.end(), [](const Camera* c){ return !c->GetEnable(); }), cameras.end());
	mrList.erase(std::remove_if(mrList.begin(), mrList.end(), [](const MeshRender* mr){ return !mr->GetEnable(); }), mrList.end());
	trList.erase(std::remove_if(trList.begin(), trList.end(), [](const TextRender* tr){ return !tr->GetEnable(); }), trList.end());

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glBindTexture(GL_TEXTURE_2D, ColorBuffer);

	for(Camera* cam : cameras){
		ViewportRect v = cam->GetViewportRect();
		glViewport(static_cast<GLint>(screenSize.x * v.x), static_cast<GLint>(screenSize.y * v.y), static_cast<GLsizei>(screenSize.x * v.width), static_cast<GLsizei>(screenSize.y * v.height));

		//Render the sky background if there is one
		if(sky != nullptr){
			sky->Render(cam);
		}

		//Loop through all MeshRender's in the scene and render them (if they're enabled)
		for(MeshRender* mr : mrList){
			mr->Render(cam);
		}

		//Clear the depth buffer before drawing text
		//This guarantees that text will always be visible no matter how close anything else is to the camera
		glClear(GL_DEPTH_BUFFER_BIT);
		//Loop through all TextRender components in the scene and render them if they're enabled
		for(TextRender* tr : trList){
			tr->Render(cam);
		}
	}
	

	//Update the window to show the new rendered frame
	window->UpdateWindow();
}

ScreenCoordinate RenderEngine::ScreenSize(){
	return screenSize;
}

void RenderEngine::OnResize(const int w_, const int h_){
	screenSize = ScreenCoordinate(w_, h_);
	window->SetWindowSize(w_, h_);

	for(Camera* cam : SceneManager::CurrentScene()->GetComponentsInScene<Camera>()){
		cam->Reset();
	}
}

void RenderEngine::ClearScreen(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void RenderEngine::SetClearColor(Color color){
	glClearColor(color.r, color.g, color.b, color.a);
}

bool RenderEngine::CheckFBOStatus() {
	GLenum status;
	status = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER);

	switch (status) {
		case GL_FRAMEBUFFER_COMPLETE:
			break;

		case GL_FRAMEBUFFER_UNSUPPORTED:
			/* choose different formats */
			break;

		default:
			Debug::LogError("FrameBuffer failure: " + glGetError() , __FILE__, __LINE__);
			return false;
	}




	return true;
}