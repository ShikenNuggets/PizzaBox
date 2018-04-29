#ifndef SKY_FILE_H
#define SKY_FILE_H

#include <glew.h>

#include "../../Resource/Resource.h"

namespace PizzaBox {
	class SkyFile : public Resource {
	public:
		explicit SkyFile(const std::string fileName_);
		~SkyFile();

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