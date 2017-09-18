#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>

namespace Vault {
	class Texture {
	private:
		int id;
	public:
		Texture(); //do not use this constructor
		Texture(std::string filename);
		Texture(int id);
		~Texture();

		void Bind();
		int GetID();
		static int LoadTexture(std::string filename);
	};
}
#endif //!TEXTURE_H

