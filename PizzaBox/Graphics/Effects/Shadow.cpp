#include "Shadow.h"

#include "../../Tools/Debug.h"
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/GameManager.h"

using namespace PizzaBox;

Shadow::Shadow(std::string shaderName_)
{


}

bool Shadow::Initialize() {


}



void Shadow::Destroy() {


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

