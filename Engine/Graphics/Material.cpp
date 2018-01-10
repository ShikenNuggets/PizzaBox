#include "Material.h"

#include "../Resource/ResourceManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

Material::Material(const std::string textureName_, const Color& ambient_, const Color& diffuse_, const Color& specular_) : textureName(textureName_), ambientColor(ambient_), diffuseColor(diffuse_), specularColor(specular_){
}

Material::~Material(){
}

bool Material::Initialize(){
	texture = ResourceManager::LoadResource<Texture>(textureName);
	if(texture != nullptr){
		Debug::LogError(textureName + " could not be loaded!");
		return false;
	}

	return true;
}

void Material::Destroy(){
	ResourceManager::UnloadResource(textureName);
	texture = nullptr;
}

Texture* Material::GetTexture(){ 
	return texture;
}

Color Material::GetAmbient(){ 
	return ambientColor;
}

Color Material::GetDiffuse(){
	return diffuseColor;
}

Color Material::GetSpecular(){
	return specularColor;
}

void Material::SetAmbient(const Color& c){
	ambientColor = c;
}

void Material::SetDiffuse(const Color& c){
	diffuseColor = c;
}

void Material::SetSpecular(const Color& c){
	specularColor = c;
}