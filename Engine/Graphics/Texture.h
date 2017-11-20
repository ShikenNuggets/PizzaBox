#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>

#include "../Resource/Resource.h"

namespace Vault{
	class Texture : public Resource{
	public:
		Texture(std::string filePath_);
		~Texture();

		bool Load();
		void Unload();
	private:
		unsigned int textureID[2];
	};
}

#endif //!TEXTURE_H