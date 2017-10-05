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
		ResourceManager();
		~ResourceManager();
	};
}

#endif //!RESOURCE_MANAGER_H