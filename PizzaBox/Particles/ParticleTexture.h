#ifndef PARTICLE_TEXTURE_H
#define PARTICLE_TEXTURE_H

#include <glew.h>
#include <string>
#include "../Graphics/Texture.h"

namespace PizzaBox {
	class ParticleTexture {
	public:
		ParticleTexture(const std::string filePath_, int numOfTexture_);
		~ParticleTexture();

		inline GLuint GetTexture() const { return textureID; }
		inline int GetNumOfTexture() const { return numOfTexture; }
	private:
		Texture* tex;
		GLuint textureID;
		int numOfTexture;
	};
}
#endif //!PARTICLE_TEXTURE_H