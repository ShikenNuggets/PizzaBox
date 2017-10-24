#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include "../Graphics/Texture.h"

namespace Vault{
	//TODO - This class
	class ResourceManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void LoadTexture();
	private:
		ResourceManager() = delete;
		ResourceManager(const ResourceManager&) = delete;
		ResourceManager(ResourceManager&&) = delete;
		ResourceManager& operator=(const ResourceManager&) = delete;
		ResourceManager& operator=(ResourceManager&&) = delete;
		~ResourceManager() = delete;
	};
}

#endif //!RESOURCE_MANAGER_H