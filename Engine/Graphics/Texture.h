#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>

#include <glew.h>

#include "../Resource/Resource.h"

namespace Vault{
	class Texture : public Resource{
	public:
		Texture(std::string filePath_);
		~Texture();

		bool Load();
		void Unload();

		GLuint TextureID();
	private:
		//Due to some OpenGL weirdness, this needs to have 2 elements
		//If it only has one element then we get some heap corruption
		GLuint textureID[2];
	};
}

#endif //!TEXTURE_H