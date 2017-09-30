#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include "../Graphics/Texture.h"
#include <map>

namespace Vault{
	//TODO - This class
	class ResourceManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void TextureLoader();
	private:
		ResourceManager();
		~ResourceManager();

		static ResourceManager* instance;

		//std::map<std::string, Texture*> mTexture;
	};
}

#endif //!RESOURCE_MANAGER_H