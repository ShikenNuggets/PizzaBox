#include "ReflectiveMaterial.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/SceneManager.h"

using namespace PizzaBox;

ReflectiveMaterial::ReflectiveMaterial(bool isReflective_, float refractionIndex_) : MeshMaterial("ReflectiveShader"), isReflective(isReflective_), refractionIndex(refractionIndex_){
}

ReflectiveMaterial::~ReflectiveMaterial(){
}

bool ReflectiveMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void ReflectiveMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));

	//Light
	shader->BindColor("BaseAmbient", RenderEngine::baseAmbient);	//Base Lighting on all Object so they appear 
	//Handles Point lighting
	for(unsigned int i = 0; i < pointLights_.size(); i++){
		pointLights_[i]->HandleLight(shader, i);
	}
	shader->BindInt("NumPntLight", static_cast<GLint>(pointLights_.size()));

	//Handles Directional lighting
	for(unsigned int i = 0; i < dirLights_.size(); i++){
		dirLights_[i]->HandleLight(shader, i);
	}
	shader->BindInt("NumDirLight", static_cast<GLint>(dirLights_.size()));

	//Handles Spot lighting
	for(unsigned int i = 0; i < spotLights.size(); i++){
		spotLights[i]->HandleLight(shader, i);
	}
	shader->BindInt("NumSPLight", static_cast<GLint>(spotLights.size()));

	shader->BindInt("isReflective", isReflective);
	shader->BindCubeMap(GL_TEXTURE0, SceneManager::CurrentScene()->sky->GetSkyboxTexture());
	shader->BindFloat("refractionIndex", refractionIndex);
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
}

void ReflectiveMaterial::Destroy(){
	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}