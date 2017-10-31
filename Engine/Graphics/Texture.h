#ifndef TEXTURE_H
#define TEXTURE_H

#include "../Resource/Resource.h"
#include <string>


namespace Vault{
	class Texture : public Resource {
	public:
		Texture(std::string filePath);
		~Texture();

		void Load();
		void Unload();
	private:
		unsigned int textureID[2];
	};
}

#endif //!TEXTURE_H