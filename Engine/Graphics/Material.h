#ifndef MATERIAL_H
#define MATERIAL_H

#include "Texture.h"
#include "Shader.h"
namespace Vault{
	class Material{
	public:
		Material(const std::string texName, const float shiny, const std::string shaderName_ = "DefaultShader");
		Material(const std::string diffMapName, const std::string specMapName, const float shiny, const std::string shaderName_ = "DefaultShader");
		~Material();

		bool Initialize();
		void Destroy();

		Shader* GetShader();
		Texture* GetDiffuseMap();
		Texture* GetSpecularMap();
		float* GetShininess();

		void SwitchShader(const std::string tempShader);
		void SetShininess(const float s);

	private:
		std::string shaderName;
		std::string diffuseMapName;
		std::string specularMapName;
		Shader* shader;
		Texture* diffuseMap;
		Texture* specularMap;
		float shininess;
	};

}

#endif // !MATERIAL_H