#include "TexturedMaterial.h"

#include "../../Resource/ResourceManager.h"

using namespace PizzaBox;

TexturedMaterial::TexturedMaterial(const std::string diffMap_, bool lit_, const std::string specMap_, const float shiny_) : MeshMaterial("DefaultShader", lit_), diffuseMapName(diffMap_), diffuseMap(nullptr), specularMap(nullptr), shininess(shiny_){
	_ASSERT(!diffuseMapName.empty());

	if(specMap_.empty()){
		specularMapName = diffuseMapName;
	}else{
		specularMapName = specMap_;
	}
}

TexturedMaterial::~TexturedMaterial(){
}

bool TexturedMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	diffuseMap = ResourceManager::LoadResource<Texture>(diffuseMapName);
	if(diffuseMap == nullptr){
		Debug::LogError(diffuseMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	specularMap = ResourceManager::LoadResource<Texture>(specularMapName);
	if(specularMap == nullptr){
		Debug::LogError(specularMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void TexturedMaterial::Destroy(){
	if(diffuseMap != nullptr){
		ResourceManager::UnloadResource(diffuseMapName);
		diffuseMap = nullptr;
	}

	if(specularMap != nullptr){
		ResourceManager::UnloadResource(specularMapName);
		specularMap = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void TexturedMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector <LightSource*>& lightList) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));
	
	//Light
	int lightCounter = 0;
	for (LightSource* light : lightList) { 
		light->HandleLight(shader, lightCounter);
		lightCounter++;
	}
	//shader->BindVector3("directionalLights[0].direction", Vector3(0.0f, 15.0f, 20.0f));
	//shader->BindColor("directionalLights[0].ambient", Color(0.3f, 0.3f, 0.3f));
	//shader->BindColor("directionalLights[0].diffuse", Color(0.8f, 0.8f, 0.8f));
	//shader->BindColor("directionalLights[0].specular", Color(1.0f, 1.0f, 1.0f));
	 
	//Material
	shader->BindFloat("material.shininess", shininess);
	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
	shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());

	shader->BindInt("isLit", lit);
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
}