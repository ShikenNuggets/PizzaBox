#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "../Graphics/Texture.h"


namespace Vault{
	class ResourceManager{
	public:
		

		static void TextureLoader();
	private:
		static ResourceManager Instance();

	};
}
#endif //!RESOURCEMANAGER_H

