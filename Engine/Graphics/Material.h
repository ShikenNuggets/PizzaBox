#ifndef MATERIAL_H
#define MATERIAL_H

#include "Color.h"
#include "Texture.h"

namespace Vault{
	class Material{
	public:
		Material(const std::string textureName_, const Color& ambient_, const Color& diffuse_, const Color& specular_);
		~Material();

		bool Initialize();
		void Destroy();

		Texture* GetTexture();
		Color GetAmbient();
		Color GetDiffuse();
		Color GetSpecular();

		void SetAmbient(const Color& c);
		void SetDiffuse(const Color& c);
		void SetSpecular(const Color& c);

	private:
		std::string textureName;
		Texture* texture;
		Color ambientColor;
		Color diffuseColor;
		Color specularColor;
	};

}

#endif // !MATERIAL_H