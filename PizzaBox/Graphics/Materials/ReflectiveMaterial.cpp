#include "ReflectiveMaterial.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/SceneManager.h"

using namespace PizzaBox;

ReflectiveMaterial::ReflectiveMaterial(bool isReflective_, float refractionIndex_) : MeshMaterial("ReflectiveShader"), isReflective(isReflective_), refractionIndex(refractionIndex_){
	projectionMatrixID = nullptr;
	viewMatrixID = nullptr;
	modelMatrixID = nullptr;
	viewPosID = nullptr;
	baseAmbientID = nullptr;
	dirLightCountID = nullptr;
	pointLightCountID = nullptr;
	spotLightCountID = nullptr;
	isReflectiveID = nullptr;
	refractionIndexID = nullptr;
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

	shader->BindColor(baseAmbientID->id, RenderEngine::baseAmbient);
	
	shader->BindInt(dirLightCountID->id, static_cast<GLint>(dirLights_.size()));
	for(unsigned int i = 0; i < dirLights_.size(); i++){
		shader->BindDirectionalLight(i, dirLights_[i]);
	}
	
	shader->BindInt(pointLightCountID->id, static_cast<GLint>(pointLights_.size()));
	for(unsigned int i = 0; i < pointLights_.size(); i++){
		shader->BindPointLight(i, pointLights_[i]);
	}

	shader->BindInt(spotLightCountID->id, static_cast<GLint>(spotLights.size()));
	for(unsigned int i = 0; i < spotLights.size(); i++){
		shader->BindSpotLight(i, spotLights[i]);
	}

	shader->BindInt(isReflectiveID->id, isReflective);
	shader->BindFloat(refractionIndexID->id, refractionIndex);
	shader->BindCubeMap(GL_TEXTURE0, SceneManager::CurrentScene()->GetSky()->GetSkyboxTexture());
}

void ReflectiveMaterial::SetupUniforms(){
	projectionMatrixID = new Uniform(shader, "projectionMatrix");
	viewMatrixID = new Uniform(shader, "viewMatrix");
	modelMatrixID = new Uniform(shader, "modelMatrix");
	viewPosID = new Uniform(shader, "viewPos");
	baseAmbientID = new Uniform(shader, "BaseAmbient");
	dirLightCountID = new Uniform(shader, "NumDirLight");
	pointLightCountID = new Uniform(shader, "NumPntLight");
	spotLightCountID = new Uniform(shader, "NumSPLight");
	isReflectiveID = new Uniform(shader, "isReflective");
	refractionIndexID = new Uniform(shader, "refractionIndex");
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

	if(baseAmbientID != nullptr){
		delete baseAmbientID;
		baseAmbientID = nullptr;
	}

	if(pointLightCountID != nullptr){
		delete pointLightCountID;
		pointLightCountID = nullptr;
	}

	if(dirLightCountID != nullptr){
		delete dirLightCountID;
		dirLightCountID = nullptr;
	}

	if(spotLightCountID != nullptr){
		delete spotLightCountID;
		spotLightCountID = nullptr;
	}

	if(isReflectiveID != nullptr){
		delete isReflectiveID;
		isReflectiveID = nullptr;
	}

	if(refractionIndexID != nullptr){
		delete refractionIndexID;
		refractionIndexID = nullptr;
	}
}