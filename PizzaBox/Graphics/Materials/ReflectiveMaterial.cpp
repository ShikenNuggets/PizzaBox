#include "ReflectiveMaterial.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/SceneManager.h"
#include "../Effects/Shadows.h"
using namespace PizzaBox;

ReflectiveMaterial::ReflectiveMaterial(bool isReflective_, float refractionIndex_) : MeshMaterial("ReflectiveShader"), isReflective(isReflective_), refractionIndex(refractionIndex_){
	projectionMatrixID = nullptr;
	viewMatrixID = nullptr;
	modelMatrixID = nullptr;
	viewPosID = nullptr;
	isReflectiveID = nullptr;
	refractionIndexID = nullptr;
	fogColorID = nullptr;
	fogDensityID = nullptr;
	fogGradientID = nullptr;
}

ReflectiveMaterial::~ReflectiveMaterial(){
}

bool ReflectiveMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	SetupUniforms();

	return true;
}

void ReflectiveMaterial::Destroy(){
	CleanupUniforms();

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void ReflectiveMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights) const{
	shader->Use();

	shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
	shader->BindMatrix4(modelMatrixID->id, model_);
	shader->BindVector3(viewPosID->id, camera_->GetGameObject()->GlobalPosition());

	shader->BindInt(isReflectiveID->id, isReflective);
	shader->BindFloat(refractionIndexID->id, refractionIndex);
	shader->BindCubeMap(GL_TEXTURE0, SceneManager::CurrentScene()->GetSky()->GetSkyboxTexture());
	shader->BindColor(fogColorID->id, RenderEngine::GetFogColor());
	shader->BindFloat(fogDensityID->id, RenderEngine::GetFogDensity());
	shader->BindFloat(fogGradientID->id, RenderEngine::GetFogGradient());
}

void ReflectiveMaterial::SetupUniforms(){
	projectionMatrixID = new Uniform(shader, "projectionMatrix");
	viewMatrixID = new Uniform(shader, "viewMatrix");
	modelMatrixID = new Uniform(shader, "modelMatrix");
	viewPosID = new Uniform(shader, "viewPos");
	isReflectiveID = new Uniform(shader, "isReflective");
	refractionIndexID = new Uniform(shader, "refractionIndex");
	fogColorID = new Uniform(shader, "fogColor");
	fogDensityID = new Uniform(shader, "density");
	fogGradientID = new Uniform(shader, "gradient");
}

void ReflectiveMaterial::CleanupUniforms(){
	if(projectionMatrixID != nullptr){
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}

	if(viewMatrixID != nullptr){
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}

	if(modelMatrixID != nullptr){
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}

	if(viewPosID != nullptr){
		delete viewPosID;
		viewPosID = nullptr;
	}

	if(isReflectiveID != nullptr){
		delete isReflectiveID;
		isReflectiveID = nullptr;
	}

	if(refractionIndexID != nullptr){
		delete refractionIndexID;
		refractionIndexID = nullptr;
	}

	if(fogColorID != nullptr){
		delete fogColorID;
		fogColorID = nullptr;
	}

	if(fogDensityID != nullptr){
		delete fogDensityID;
		fogDensityID = nullptr;
	}

	if(fogGradientID != nullptr){
		delete fogGradientID;
		fogGradientID = nullptr;
	}
}