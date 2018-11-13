#include "ReflectiveMaterial.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/SceneManager.h"

using namespace PizzaBox;

ReflectiveMaterial::ReflectiveMaterial(bool isReflective_, float refractionIndex_) : MeshMaterial("ReflectiveShader"), isReflective(isReflective_), refractionIndex(refractionIndex_){
	projectionMatrixID = 0;
	viewMatrixID = 0;
	modelMatrixID = 0;
	normalMatrixID = 0;
	viewPosID = 0;
	baseAmbientID = 0;
	dirLightCountID = 0;
	pointLightCountID = 0;
	spotLightCountID = 0;
	isReflectiveID = 0;
	refractionIndexID = 0;
}

ReflectiveMaterial::~ReflectiveMaterial(){
}

bool ReflectiveMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	projectionMatrixID = shader->GetUniformID("projectionMatrix");
	viewMatrixID = shader->GetUniformID("viewMatrix");
	modelMatrixID = shader->GetUniformID("modelMatrixID");
	normalMatrixID = shader->GetUniformID("normalMatrix");
	viewPosID = shader->GetUniformID("viewPos");
	baseAmbientID = shader->GetUniformID("BaseAmbient");
	dirLightCountID = shader->GetUniformID("NumDirLight");
	pointLightCountID = shader->GetUniformID("NumPntLight");
	spotLightCountID = shader->GetUniformID("NumSPLight");
	isReflectiveID = shader->GetUniformID("isReflective");
	refractionIndexID = shader->GetUniformID("refractionIndex");

	return true;
}

void ReflectiveMaterial::Destroy(){
	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void ReflectiveMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights) const{
	shader->Use();

	shader->BindMatrix4(projectionMatrixID, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID, camera_->GetViewMatrix());
	shader->BindMatrix4(modelMatrixID, model_);
	shader->BindMatrix3(normalMatrixID, model_.ToMatrix3());
	shader->BindVector3(viewPosID, camera_->GetGameObject()->GlobalPosition());

	shader->BindColor(baseAmbientID, RenderEngine::baseAmbient);
	
	shader->BindInt(dirLightCountID, static_cast<GLint>(dirLights_.size()));
	for(unsigned int i = 0; i < dirLights_.size(); i++){
		shader->BindDirectionalLight(i, dirLights_[i]);
	}
	
	shader->BindInt(pointLightCountID, static_cast<GLint>(pointLights_.size()));
	for(unsigned int i = 0; i < pointLights_.size(); i++){
		shader->BindPointLight(i, pointLights_[i]);
	}

	shader->BindInt(spotLightCountID, static_cast<GLint>(spotLights.size()));
	for(unsigned int i = 0; i < spotLights.size(); i++){
		shader->BindSpotLight(i, spotLights[i]);
	}

	shader->BindInt(isReflectiveID, isReflective);
	shader->BindFloat(refractionIndexID, refractionIndex);
	shader->BindCubeMap(GL_TEXTURE0, SceneManager::CurrentScene()->GetSky()->GetSkyboxTexture());
}