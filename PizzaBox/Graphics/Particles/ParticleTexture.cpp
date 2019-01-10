#include "ParticleTexture.h"

#include "../../Resource/ResourceManager.h"

using namespace PizzaBox;

ParticleTexture::ParticleTexture(const std::string& filePath_, int numOfTexture_) : textureName(filePath_), numOfTexture(numOfTexture_){
	texture = ResourceManager::LoadResource<Texture>(textureName);
	if(texture == nullptr){
		Debug::LogError(filePath_ + " could not be loaded!", __FILE__, __LINE__);
		throw std::exception("Texture initialization failure!");
	}
}

ParticleTexture::~ParticleTexture(){
	ResourceManager::UnloadResource(textureName);
}