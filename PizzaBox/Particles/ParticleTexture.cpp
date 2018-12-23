#include "ParticleTexture.h"
#include "../Resource/ResourceManager.h"

using namespace PizzaBox;

ParticleTexture::ParticleTexture(const std::string filePath_, int numOfTexture_) : textureID(0), numOfTexture(numOfTexture_) {

	tex = ResourceManager::LoadResource<Texture>(filePath_);
	if (tex == nullptr) {
		Debug::LogError(filePath_ + " could not be loaded!", __FILE__, __LINE__);
		//_ASSERT(false);
		//_ASSERT(true);
	}
	textureID = tex->TextureID();
}


ParticleTexture::~ParticleTexture() {

}
