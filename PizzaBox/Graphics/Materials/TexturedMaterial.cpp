#include "TexturedMaterial.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

TexturedMaterial::TexturedMaterial(const std::string diffMap_, const std::string specMap_, const std::string normalMap_, const float shiny_) : MeshMaterial("DefaultShader"), diffuseMapName(diffMap_), diffuseMap(nullptr), specularMap(nullptr), normalMapName(normalMap_),normalMap(nullptr), shininess(shiny_){
	_ASSERT(!diffuseMapName.empty());

	if(specMap_.empty()){
		specularMapName = diffuseMapName;
	}else{
		specularMapName = specMap_;
	}
	if (normalMap_.empty()) {
		normalMapName = diffuseMapName;
	}
	else {
		normalMapName = normalMap_;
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

	normalMap = ResourceManager::LoadResource<Texture>(normalMapName);
	if (normalMap == nullptr) {
		Debug::LogError(normalMapName + " could not be loaded!", __FILE__, __LINE__);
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

	if (normalMap != nullptr) {
		ResourceManager::UnloadResource(normalMapName);
		normalMap = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void TexturedMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PntLight, const std::vector <SpotLight*>& StLight) const {
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));
	
	//Light
	shader->BindColor("BaseAmbient", RenderEngine::baseAmbient);						//Base Lighting on all Object so they appear 
		//Handles Point lighting
	int PntLightCounter = 0;
	for (PointLight* light : PntLight) {
		light->HandleLight(shader, PntLightCounter);
		PntLightCounter++;
	}
	shader->BindInt("NumPntLight", PntLightCounter);
		//Handles Directional lighting
	int DirLightCounter = 0;
	for (DirectionalLight* light : DirLight) {
		light->HandleLight(shader, DirLightCounter);
		DirLightCounter++;
	}
	shader->BindInt("NumDirLight", DirLightCounter);
		//Handles Spot lighting
	int STLightCounter = 0;
	for (SpotLight* light : StLight) {
		light->HandleLight(shader, STLightCounter);
		STLightCounter++;
	}
	shader->BindInt("NumSPLight", STLightCounter);
	 
	//Material
	shader->BindFloat("material.shininess", shininess);
	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
	shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());
	shader->BindTexture(GL_TEXTURE2, normalMap->TextureID());
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
}

void TexturedMaterial::PossibleUpdate() {
}