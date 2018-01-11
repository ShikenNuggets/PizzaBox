#ifndef MATERIAL_H
#define MATERIAL_H

#include "Color.h"
#include "Texture.h"

namespace Vault{
	class Material{
	public:
		Material(const std::string texName, const float shiny);
		Material(const std::string diffMapName, const std::string specMapName, const float shiny);
		~Material();

		bool Initialize();
		void Destroy();

		Texture* GetDiffuseMap();
		Texture* GetSpecularMap();
		float* GetShininess();

		void SetShininess(const float s);

	private:
		std::string diffuseMapName;
		std::string specularMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		float shininess;
	};

}

#endif // !MATERIAL_H