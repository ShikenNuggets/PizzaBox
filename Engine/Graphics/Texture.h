#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>

namespace Vault{
	class Texture{
	public:
		Texture(std::string filename);
		Texture(unsigned int id);
		~Texture();

		void Bind();
		int GetID();
		static int LoadTexture(std::string filename);
	private:
		int id;
	};
}

#endif //!TEXTURE_H