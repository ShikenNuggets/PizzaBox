#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>

namespace Vault {
	class Texture {
	private:
		unsigned int id;
		//GLuint tex;
	public:
		Texture();
		Texture(std::string filename);
		Texture(unsigned int id);
		~Texture();

		void Bind();
		int GetID();
		static int LoadTexture(std::string filename);
	};
}
#endif //!TEXTURE_H