#include "Shadow.h"

#include "../../Tools/Debug.h"
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/GameManager.h"

using namespace PizzaBox;

Shadow::Shadow(std::string shaderName_) : shader(nullptr), fbo(nullptr), shaderName(shaderName_)
{


}

bool Shadow::Initialize() {

	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if (shader == nullptr) {
		Debug::LogError("Shader did not load");
		return false;
	}

	fbo = new ShadowFBO(RenderEngine::ScreenSize());
	if (fbo->Initialize() == false) {
		Debug::LogError("Shadow FBO could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	return true;

}



void Shadow::Destroy() {
	
	if (fbo != nullptr) {
		fbo->Destroy();
		delete fbo;
		fbo = nullptr;
	}

	if (shader != nullptr) {
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}

}


void Shadow::Update() {
	shader->Use();

}

Shadow::~Shadow()
{
}

void Shadow::OnResize() {
	if (fbo != nullptr) {
		fbo->Destroy();
		delete fbo;
		fbo = nullptr;
	}

	fbo = new ShadowFBO(RenderEngine::ScreenSize());
	if (fbo->Initialize() == false) {
		Debug::DisplayFatalErrorMessage("Initialization Error", "Horizontal Blur FBO could not be initialized!");
		GameManager::Stop();
	}
}

