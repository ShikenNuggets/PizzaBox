#include "RenderEngine.h"

#include <algorithm>

#include "../Core/SceneManager.h"
#include "../Graphics/MeshRender.h"
#include "../Graphics/Text/TextRender.h"
#include "../Graphics/Camera.h"
#include "../Core/GameManager.h"
#include "Sky/SkyBox.h"

using namespace PizzaBox;

//Initialize static variables here
Window* RenderEngine::window = nullptr;
ScreenCoordinate RenderEngine::screenSize = ScreenCoordinate(800, 600);
//HorizontalBlur* RenderEngine::horBlur = nullptr;
//VerticalBlur* RenderEngine::verBlur = nullptr;
FBO* RenderEngine::MSfbo = nullptr;
FBO* RenderEngine::fbo = nullptr; 


bool RenderEngine::Initialize(const ScreenCoordinate& sc) {
	screenSize = sc;

	//Create and initialize a Window
	window = new Window(GameManager::Name(), screenSize, false);
	if(window->Initialize() == false){
		Debug::LogError("Window could not be initialized!", __FILE__, __LINE__);
		return false;
	}

#ifdef _DEBUG
	if (glDebugMessageCallback) {
		//Setup our debug callback if debug messages are available
		glEnable(GL_DEBUG_OUTPUT);
		glDebugMessageCallback((GLDEBUGPROC)Debug::GLDebugCallback, nullptr);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, true);
		Debug::Log("Registered OpenGL Debug Callback function", __FILE__, __LINE__);
	}
	else {
		Debug::LogWarning("Could not setup OpenGL Debug Callback");
	}
#endif //_DEBUG
	  
	#ifdef _DEBUG
	if(glDebugMessageCallback){
		//Setup our debug callback if debug messages are available
		glEnable(GL_DEBUG_OUTPUT);
		glDebugMessageCallback((GLDEBUGPROC)Debug::GLDebugCallback, nullptr);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, true);
		Debug::Log("Registered OpenGL Debug Callback function", __FILE__, __LINE__);
	}else{
		Debug::LogWarning("Could not setup OpenGL Debug Callback");
	}
	#endif //_DEBUG

	//Set OpenGL stuff
	glFrontFace(GL_CCW);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_DEPTH_CLAMP);
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_MULTISAMPLE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	/*MSfbo = new FBO(screenSize);
	MSfbo->frameBuffer = MSfbo->CreateFrameBuffer();
	MSfbo->ColorTexture = MSfbo->CreateMultisampledColorTextureAttachment();
	MSfbo->DepthBuffer = MSfbo->CreateMultisampledDepthBufferAttachment();
	if (MSfbo->CheckFBOStatus() == false) {
		Debug::LogError("Multi sampling FBO could not be initialized!", __FILE__, __LINE__);
		return false;
	}
	MSfbo->UnBindFrameBuffer();*/
	//post FBO
	fbo = new FBO(screenSize);
	fbo->frameBuffer = fbo->CreateFrameBuffer();
	fbo->ColorTexture = fbo->CreateColorTextureAttachment();
	fbo->DepthBuffer = fbo->CreateDepthBufferAttachment();
	if (fbo->CheckFBOStatus() == false) {
		Debug::LogError("FBO could not be initialized!", __FILE__, __LINE__);
		return false;
	}
	fbo->UnBindFrameBuffer();
	//verBlur = new VerticalBlur(screenSize);
	//horBlur = new HorizontalBlur(screenSize);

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
	glDisable(GL_MULTISAMPLE);

	if (MSfbo != nullptr) {
		MSfbo->Destroy();
		delete MSfbo;
		MSfbo = nullptr;
	} 

	if (fbo != nullptr) {
		fbo->Destroy();
		delete fbo;
		fbo = nullptr;
	}

	//if(verBlur != nullptr){
	//	delete verBlur;
	//	verBlur = nullptr;
	//}

	//if (horBlur != nullptr) {
	//	delete horBlur;
	//	horBlur = nullptr;
	//}

	if (window != nullptr) {
		window->Destroy();
		delete window;
		window = nullptr;
	}
}

void RenderEngine::Render(){  
	ClearScreen();

	fbo->Render();

	//Get all cameras and renderable components in the scene
	std::vector<Camera*> cameras = SceneManager::CurrentScene()->GetComponentsInScene<Camera>();
	std::vector<MeshRender*> mrList = SceneManager::CurrentScene()->GetComponentsInScene<MeshRender>();
	std::vector<TextRender*> trList = SceneManager::CurrentScene()->GetComponentsInScene<TextRender>();
	Sky* sky = SceneManager::CurrentScene()->sky;

	//Remove any disabled components since we don't need to do anything with them
	cameras.erase(std::remove_if(cameras.begin(), cameras.end(), [](const Camera* c){ return !c->GetEnable(); }), cameras.end());
	mrList.erase(std::remove_if(mrList.begin(), mrList.end(), [](const MeshRender* mr){ return !mr->GetEnable(); }), mrList.end());
	trList.erase(std::remove_if(trList.begin(), trList.end(), [](const TextRender* tr){ return !tr->GetEnable(); }), trList.end());
	 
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
	fbo->UnBindFrameBuffer();

	fbo->ResolveToScreen();
	//print out the id of the frame buffer being used
	/*GLint result;
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &result);
	std::cout << "FrameBuffer being used: " << result << std::endl;*/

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

	//MSfbo->UpdateScreenSize(screenSize);
	fbo->UpdateScreenSize(screenSize);

	//Update Ver and Hor FBO screen sizes
	//....
}

bool RenderEngine::GetWindowFullscreen(){
	return window->IsFullscreen();
}

void RenderEngine::SetWindowFullscreen(bool fullscreen_){
	window->SetFullscreen(fullscreen_);
}

void RenderEngine::ClearScreen(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void RenderEngine::SetClearColor(Color color){
	glClearColor(color.r, color.g, color.b, color.a);
}

