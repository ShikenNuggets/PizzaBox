#include "Material.h"

#include "../Resource/ResourceManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

//Just use the diffuse map as the specular map if no specular map is set
Material::Material(const std::string texName, const float shiny) : diffuseMapName(texName), specularMapName(texName), shininess(shiny){
	//Make sure an actual name was passed in
	_ASSERT(!texName.empty());
}

Material::Material(const std::string diffMapName, const std::string specMapName, const float shiny) : diffuseMapName(diffMapName), specularMapName(specMapName), shininess(shiny){
	//Make sure an actual name was passed in
	_ASSERT(!diffMapName.empty());
	_ASSERT(!specMapName.empty());
}

Material::~Material(){
}

bool Material::Initialize(){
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