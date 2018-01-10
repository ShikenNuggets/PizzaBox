#include "Material.h"

#include "../Resource/ResourceManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

//Just use the diffuse map as the specular map if no specular map is set
Material::Material(const std::string texName, const float shiny) : diffuseMapName(texName), specularMapName(texName), shininess(shiny){
}

Material::Material(const std::string diffMapName, const std::string specMapName, const float shiny) : diffuseMapName(diffMapName), specularMapName(specMapName), shininess(shiny){
}

Material::~Material(){
}

bool Material::Initialize(){
	diffuseMap = ResourceManager::LoadResource<Texture>(diffuseMapName);
	if(diffuseMap == nullptr){
		Debug::LogError(diffuseMapName + " could not be loaded!");
		return false;
	}

	specularMap = ResourceManager::LoadResource<Texture>(specularMapName);
	if(specularMap == nullptr){
		Debug::LogError(specularMapName + " could not be loaded!");
		return false;
	}

	return true;
}

void Material::Destroy(){
	ResourceManager::UnloadResource(diffuseMapName);
	diffuseMap = nullptr;

	ResourceManager::UnloadResource(specularMapName);
	specularMap = nullptr;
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

void Material::SetShininess(const float s){
	shininess = s;
}