#include "Shadow.h"

#include "../../Tools/Debug.h"
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/GameManager.h"

using namespace PizzaBox;

Shadow::Shadow(std::string shaderName_) : shader(nullptr), fbo(nullptr), shaderName(shaderName_)
{
	projectionMatrixID = nullptr;
	viewMatrixID = nullptr;
	lightSpaceMatrixID = nullptr;
	modelMatrixID = nullptr;
	viewPosID = nullptr;
}

bool Shadow::Initialize() {

	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if (shader == nullptr) {
		Debug::LogError("Shader did not load");
		return false;
	}

	projectionMatrixID = new Uniform(shader, "projection");
	viewMatrixID = new Uniform(shader, "view");
	lightSpaceMatrixID = new Uniform(shader, "lightSpaceMatrix");
	modelMatrixID = new Uniform(shader, "model");
	for (unsigned int i = 0; i < 32; i++) {

		lightPosID.push_back(new Uniform(shader, "lightPos[" + std::to_string(i) + "]"));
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

	if (projectionMatrixID != nullptr) {
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}

	if (viewMatrixID != nullptr) {
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}

	if (lightSpaceMatrixID != nullptr) {
		delete lightSpaceMatrixID;
		lightSpaceMatrixID = nullptr;
	}

	if (modelMatrixID != nullptr) {
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}


	if (viewPosID != nullptr) {
		delete viewPosID;
		viewPosID = nullptr;
	}

	for (Uniform* u : lightPosID) {
		delete u;
		u = nullptr;
	}





}


void Shadow::DoShadowProcessing(const std::vector<DirectionalLight*>& dirLights_, const Camera* camera_, GLuint diffuseTexture_, GLuint shadowMapTexture_) {
	shader->Use();
	//VERTEXT SHADER
	shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
	Matrix4 lightSpaecMatrix = camera_->GetProjectionMatrix() *  camera_->GetViewMatrix();
	shader->BindMatrix4(lightSpaceMatrixID->id, lightSpaecMatrix);
	
	shader->BindMatrix4(modelMatrixID->id, Matrix4::Identity());
	
	//FRAGMENT SHADER
	shader->BindTexture(GL_TEXTURE0, diffuseTexture_);
	shader->BindTexture(GL_TEXTURE1, shadowMapTexture_);
	shader->BindVector3(viewPosID->id, camera_->GetGameObject()->GlobalPosition());
	shader->BindInt(dirLightCountID->id, static_cast<GLint>(dirLights_.size()));
	
	for (unsigned int i = 0; i < dirLights_.size(); i++) {
		shader->BindDirectionalLight(i, dirLights_[i]);		
		shader->BindVector3(lightPosID[i]->id, dirLights_[i]->GetGameObject()->GetPosition());

	}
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
		Debug::DisplayFatalErrorMessage("Initialization Error", "Shadow FBO could not be initialized!");
		GameManager::Stop();
	}
}

