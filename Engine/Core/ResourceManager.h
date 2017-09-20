#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "../Graphics/Texture.h"
#include <map>

namespace Vault{
	class ResourceManager{
	public:
		

		static void TextureLoader();
	private:
		static ResourceManager Instance();

		std::map<std::string, Texture*> mTexture;
	};
}
#endif //!RESOURCEMANAGER_H

