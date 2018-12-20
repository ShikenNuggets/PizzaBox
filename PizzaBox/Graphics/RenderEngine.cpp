#include "RenderEngine.h"

#include <algorithm>

#include "../Core/SceneManager.h"
#include "../Graphics/MeshRender.h"
#include "../Graphics/Text/TextRender.h"
#include "../Graphics/Camera.h"
#include "../Core/GameManager.h"
#include "Sky/SkyBox.h"
#include "../Core/Config.h"
#include "Effects/PostProcessing.h"
#include "UI/UIManager.h"

using namespace PizzaBox;

//Initialize static variables here
Window* RenderEngine::window = nullptr;
ScreenCoordinate RenderEngine::screenSize = ScreenCoordinate(800, 600); 
MultisampleFBO* RenderEngine::MSfbo = nullptr;
MainFBO* RenderEngine::fbo = nullptr; 
Color RenderEngine::baseAmbient = Color(0.1f,0.1f,0.1f);

std::vector<Camera*> RenderEngine::cams;
std::vector<MeshRender*> RenderEngine::mrs;
std::vector<TextRender*> RenderEngine::trs;
std::vector<DirectionalLight*> RenderEngine::dirs;
std::vector<PointLight*> RenderEngine::points;
std::vector<SpotLight*> RenderEngine::spots;
std::vector<ParticleSystem*> RenderEngine::pSystems;

bool RenderEngine::Initialize(){
	screenSize = ScreenCoordinate(Config::GetInt("WindowX"), Config::GetInt("WindowY"));

	//Create and initialize a Window
	window = new Window(GameManager::Name(), screenSize, Config::GetBool("Fullscreen"), Config::GetBool("Borderless"));
	if(window->Initialize() == false){
		Debug::LogError("Window could not be initialized!", __FILE__, __LINE__);
		return false;
	}
	//print out the graphic card being used!
	std::string GraphicCard = reinterpret_cast< char const * >(glGetString(GL_RENDERER));
	Debug::Log("Active Graphic Card: " + GraphicCard);

#ifdef _DEBUG
	if (glDebugMessageCallback) {
		//Setup our debug callback if debug messages are available
		glEnable(GL_DEBUG_OUTPUT);
		glDebugMessageCallback((GLDEBUGPROC)Debug::GLDebugCallback, nullptr);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, true);
		Debug::Log("Registered OpenGL Debug Callback function", __FILE__, __LINE__);
	} else {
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

	MSfbo = new MultisampleFBO(screenSize);
	if(MSfbo->Initialize() == false){
		Debug::LogError("Multisample FBO could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	fbo = new MainFBO(screenSize);
	if(fbo->Initialize() == false){
		Debug::LogError("FBO could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	ResourceManager::AddResource("ScreenShader", new Shader("Resources/Shaders/ScreenShaderVert.glsl", "Resources/Shaders/ScreenShaderFrag.glsl", 2, 0, "position", 1, "vTexture"));
	PostProcessing::Initialize("ScreenShader");

	SetClearColor(Color::Black);

	//Set the clear color to dark gray if we're in the Debug configuration
#ifdef _DEBUG
	SetClearColor(Color::DarkGray);
#endif //_DEBUG

	if(UIManager::Initialize() == false){
		Debug::LogError("UI Manager could not be initialized!");
		return false;
	}

	//Clear and update the screen to that's it's filled in with something
	ClearScreen();
	window->UpdateWindow();

	return true;
}

void RenderEngine::Destroy(){
	UIManager::Destroy();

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

	if(fbo != nullptr){
		fbo->Destroy();
		delete fbo;
		fbo = nullptr;
	}

	PostProcessing::Destroy();

	if(window != nullptr){
		window->Destroy();
		delete window;
		window = nullptr;
	}
}

void RenderEngine::RegisterCamera(Camera* cam_){
	_ASSERT(cam_ != nullptr);
	cams.push_back(cam_);
}

void RenderEngine::RegisterMeshRender(MeshRender* mr_){
	_ASSERT(mr_ != nullptr);
	mrs.push_back(mr_);
}

void RenderEngine::RegisterTextRender(TextRender* tr_){
	_ASSERT(tr_ != nullptr);
	trs.push_back(tr_);
}

void RenderEngine::RegisterDirectionalLight(DirectionalLight* dir_){
	_ASSERT(dir_ != nullptr);
	dirs.push_back(dir_);
}

void RenderEngine::RegisterPointLight(PointLight* point_){
	_ASSERT(point_ != nullptr);
	points.push_back(point_);
}

void RenderEngine::RegisterSpotLight(SpotLight* spot_){
	_ASSERT(spot_ != nullptr);
	spots.push_back(spot_);
}

void RenderEngine::RegisterParticleSystem(ParticleSystem* sys_) {
	_ASSERT(sys_ != nullptr);
	pSystems.push_back(sys_);
}
 
void RenderEngine::UnregisterCamera(Camera* cam_){
	_ASSERT(cam_ != nullptr);
	cams.erase(std::remove(cams.begin(), cams.end(), cam_), cams.end());
}

void RenderEngine::UnregisterMeshRender(MeshRender* mr_){
	_ASSERT(mr_ != nullptr);
	mrs.erase(std::remove(mrs.begin(), mrs.end(), mr_), mrs.end());
}

void RenderEngine::UnregisterTextRender(TextRender* tr_){
	_ASSERT(tr_ != nullptr);
	trs.erase(std::remove(trs.begin(), trs.end(), tr_), trs.end());
}

void RenderEngine::UnregisterDirectionalLight(DirectionalLight* dir_){
	_ASSERT(dir_ != nullptr);
	dirs.erase(std::remove(dirs.begin(), dirs.end(), dir_), dirs.end());
}

void RenderEngine::UnregisterPointLight(PointLight* point_){
	_ASSERT(point_ != nullptr);
	points.erase(std::remove(points.begin(), points.end(), point_), points.end());
}

void RenderEngine::UnregisterSpotLight(SpotLight* spot_){
	_ASSERT(spot_ != nullptr);
	spots.erase(std::remove(spots.begin(), spots.end(), spot_), spots.end());
}

void RenderEngine::UnregisterParticleSystem(ParticleSystem* sys_) {
	_ASSERT(sys_ != nullptr);
	pSystems.erase(std::remove(pSystems.begin(), pSystems.end(), sys_), pSystems.end());
}

void RenderEngine::Render(){  
	ClearScreen();
	MSfbo->Bind();
	ClearScreen();

	//Get Sky component
	Sky* sky = SceneManager::CurrentScene()->GetSky();

	//Remove any disabled components since we don't need to do anything with them
	auto cameras = cams;
	cameras.erase(std::remove_if(cameras.begin(), cameras.end(), [](const Camera* c){ return !c->GetEnable(); }), cameras.end());
	auto mrList = mrs;
	mrList.erase(std::remove_if(mrList.begin(), mrList.end(), [](const MeshRender* mr){ return !mr->GetEnable(); }), mrList.end());
	auto trList = trs;
	trList.erase(std::remove_if(trList.begin(), trList.end(), [](const TextRender* tr){ return !tr->GetEnable(); }), trList.end());
	auto dirList = dirs;
	dirList.erase(std::remove_if(dirList.begin(), dirList.end(), [](const DirectionalLight* dl) { return !dl->GetEnable(); }), dirList.end());
	auto pointList = points;
	pointList.erase(std::remove_if(pointList.begin(), pointList.end(), [](const PointLight* pl) { return !pl->GetEnable(); }), pointList.end());
	auto spotList = spots;
	spotList.erase(std::remove_if(spotList.begin(), spotList.end(), [](const SpotLight* sl) { return !sl->GetEnable(); }), spotList.end());
	auto particleSystemList = pSystems;
	particleSystemList.erase(std::remove_if(particleSystemList.begin(), particleSystemList.end(), [](const ParticleSystem* ps) { return !ps->GetEnable(); }), particleSystemList.end());
	
	for(Camera* cam : cameras){
		ViewportRect v = cam->GetViewportRect();
		glViewport(static_cast<GLint>(screenSize.x * v.x), static_cast<GLint>(screenSize.y * v.y), static_cast<GLsizei>(screenSize.x * v.width), static_cast<GLsizei>(screenSize.y * v.height)); 
		//Render the sky background if there is one
		if(sky != nullptr){
			sky->Render(cam);
		}

		//Loop through all MeshRender's in the scene and render them (if they're enabled)
		for(MeshRender* mr : mrList){
			mr->Render(cam, dirList, pointList, spotList);
		} 
		//Loop through all ParticleSystem's in the scene and render them (if they're enabled)
		for (ParticleSystem* ps : particleSystemList) {
			ps->Update();
			ps->Render(cam);
		}
	}  
	MSfbo->ResolveToFBO(fbo);
	
	glClear(GL_COLOR_BUFFER_BIT);

	fbo->Bind();
	for (Camera* cam : cameras) {
		//Clear the depth buffer before drawing text
		//This guarantees that text will always be visible no matter how close anything else is to the camera
		//glClear(GL_DEPTH_BUFFER_BIT);
		//Loop through all TextRender components in the scene and render them if they're enabled
		for (TextRender* tr : trList) {
			tr->Render(cam);
		}
	}
	UIManager::Render();
	UIManager::Update();

	fbo->Unbind();
	PostProcessing::DoPostProcessing(fbo->GetColorTexture());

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
	window->SetSize(w_, h_);

	if(MSfbo != nullptr){
		MSfbo->Destroy();
		delete MSfbo;
		MSfbo = nullptr;
	}
	MSfbo = new MultisampleFBO(screenSize);
	if(MSfbo->Initialize() == false){
		Debug::LogError("Multi sampling FBO could not be initialized!", __FILE__, __LINE__);
	}

	if(fbo != nullptr){
		fbo->Destroy();
		delete fbo;
		fbo = nullptr;
	} 
	fbo = new MainFBO(screenSize);
	if(fbo->Initialize() == false){
		Debug::LogError("FBO could not be initialized!", __FILE__, __LINE__);
	}

	for(Camera* cam : SceneManager::CurrentScene()->GetComponentsInScene<Camera>()){
		cam->Reset();
	}

	PostProcessing::OnResize();

	Config::SetInt("WindowX", screenSize.x);
	Config::SetInt("WindowY", screenSize.y);

	ClearScreen();
	window->UpdateWindow();
}

bool RenderEngine::GetWindowFullscreen(){
	return window->IsFullscreen();
}

void RenderEngine::SetWindowFullscreen(bool fullscreen_){
	window->SetFullscreen(fullscreen_);

	Config::SetBool("Fullscreen", fullscreen_);
}

void RenderEngine::SetWindowResolution(ScreenCoordinate sc_){
	window->SetSize(sc_);
	SDL_SetWindowSize(window->GetWindow(), sc_.x, sc_.y);
}

void RenderEngine::SetWindowResolution(unsigned int w_, unsigned int h_){
	SetWindowResolution(ScreenCoordinate(w_, h_));
}

void RenderEngine::SetWindowBorderless(bool borderless_){
	window->SetBorderless(borderless_);
	Config::SetBool("Borderless", borderless_);
}

void RenderEngine::ShowCursor(bool show_){
	int result;
	if(show_){
		result = SDL_SetRelativeMouseMode(SDL_FALSE);
	}else{
		result = SDL_SetRelativeMouseMode(SDL_TRUE);
	}

	if(result != 0){
		Debug::LogError("Could not change cursor display mode! SDL Error: " + std::string(SDL_GetError()));
	}
}

void RenderEngine::ClearScreen(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void RenderEngine::SetClearColor(Color color){
	glClearColor(color.r, color.g, color.b, color.a);
}