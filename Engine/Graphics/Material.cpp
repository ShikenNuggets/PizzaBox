#include "Material.h"

#include "../Resource/ResourceManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

//Just use the diffuse map as the specular map if no specular map is set
Material::Material(const std::string texName, const float shiny, const std::string shaderName) : diffuseMapName(texName), specularMapName(texName), shininess(shiny){
	//Make sure an actual name was passed in
	_ASSERT(!texName.empty());
}

Material::Material(const std::string diffMapName, const std::string specMapName, const float shiny, const std::string shaderName_) : diffuseMapName(diffMapName), specularMapName(specMapName), shininess(shiny), shaderName(shaderName_){
	//Make sure an actual name was passed in
	_ASSERT(!diffMapName.empty());
	_ASSERT(!specMapName.empty());
}

Material::~Material(){
}

bool Material::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if (shader == nullptr) {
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

void Material::Destroy(){
	if(diffuseMap != nullptr){
		ResourceManager::UnloadResource(diffuseMapName);
		diffuseMap = nullptr;
	}

	if(specularMap != nullptr){
		ResourceManager::UnloadResource(specularMapName);
		specularMap = nullptr;
	}
}
Shader* Material::GetShader() {
	return shader;
}
Texture* Material::GetDiffuseMap(){ 
	return diffuseMap;
}

Texture* Material::GetSpecularMap(){
	return specularMap;
}

float* Material::GetShininess(){
	return &shininess;
}
void Material::SwitchShader(const std::string tempShader) {
	shader = ResourceManager::LoadResource<Shader>(tempShader);
	if (shader == nullptr) {
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		shader = ResourceManager::LoadResource<Shader>(shaderName);
		return;
	}
	shaderName = tempShader;
}
void Material::SetShininess(const float s){
	shininess = s;
}