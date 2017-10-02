#ifndef MATERIAL_H
#define MATERIAL_H

#include "../Math/Vector3.h"
#include "Texture.h"

namespace Vault{
	class Material{
	private:
		Texture texture;
		Vector3 color;
	public:
		Material(Texture texture_, Vector3 color_ = Vector3(0.0f, 0.0f, 0.0f));
		~Material();

		Texture GetTexture();
		void SetTexture(Texture texture_);
		Vector3 GetColor();
		void SetColor(Vector3 color_);
	};

}

#endif // !MATERIAL_H