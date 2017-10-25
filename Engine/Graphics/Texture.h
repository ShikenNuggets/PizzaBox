#ifndef TEXTURE_H
#define TEXTURE_H

#include "../Resource/Resource.h"
#include <string>
//#include <SDL_Image.h>

namespace Vault{
	class Texture : public Resource {
	public:
		Texture(std::string filePath);
		~Texture();

		void Load();
		void Unload();
	private:
	};
}

#endif //!TEXTURE_H