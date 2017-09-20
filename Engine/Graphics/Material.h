#ifndef MATERIAL_H
#define MATERIAL_H

#include "../Math/Vector3.h"
#include "Texture.h"

namespace Vault {
	class Material {
	private:
		Texture texture;
		Vector3 color;
	public:
		Material(); //do not use this constructor
		Material(Texture texture_);
		Material(Texture texture_, Vector3 color_);
		Texture GetTexture();
		void SetTexture(Texture texture_);
		Vector3 GetColor();
		void SetColor(Vector3 color_);
		~Material();
	};

}
#endif // !MATERIAL_H