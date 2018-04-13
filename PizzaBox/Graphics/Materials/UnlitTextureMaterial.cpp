#include "UnlitTextureMaterial.h"

#include "../../Resource/ResourceManager.h"

using namespace PizzaBox;

UnlitTextureMaterial::UnlitTextureMaterial(const std::string diffMap_) : MeshMaterial("UnlitTextureShader"), diffuseMapName(diffMap_), diffuseMap(nullptr){
	_ASSERT(!diffuseMapName.empty());
}

UnlitTextureMaterial::~UnlitTextureMaterial(){
}

bool UnlitTextureMaterial::Initialize(){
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

	return true;
}

void UnlitTextureMaterial::Destroy(){
	if(diffuseMap != nullptr){
		ResourceManager::UnloadResource(diffuseMapName);
		diffuseMap = nullptr;
	}
}

void UnlitTextureMaterial::Render(const Camera* camera_, const Matrix4& model_) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);

	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
}