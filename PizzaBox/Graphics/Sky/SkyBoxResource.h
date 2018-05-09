#ifndef SKY_FILE_H
#define SKY_FILE_H

#include <glew.h>

#include "../../Resource/Resource.h"

namespace PizzaBox {
	class SkyBoxResource : public Resource {
	public:
		explicit SkyBoxResource(const std::string fileName_);
		~SkyBoxResource();

		bool Load() override;
		void Unload() override;

		GLuint TextureID() const{
			return textureID;
		}

	private:
		GLuint textureID;
	};
}

#endif //!SKY_FILE_H