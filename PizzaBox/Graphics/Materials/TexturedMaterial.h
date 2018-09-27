#ifndef TEXTURED_MATERIAL_H
#define TEXTURED_MATERIAL_H

#include "MeshMaterial.h"
#include "../Texture.h"

namespace PizzaBox{
	class TexturedMaterial : public MeshMaterial{
	public:
		TexturedMaterial(const std::string diffMap_, const std::string specMap_ ="", const std::string normalMap_="", const float shiny_ = 32.0f);
		virtual ~TexturedMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight) const;

		void PossibleUpdate() override;

		Texture* GetDiffuseMap(){ return diffuseMap; }
		Texture* GetSpecularMap(){ return specularMap; }
		Texture* GetNormalMap() { return normalMap; }
		float GetShininess(){ return shininess; }

		void SetShininess(const float s_){ shininess = s_; }

	private:
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		Texture* normalMap;
		float shininess;
	};
}

#endif // !TEXTURED_MATERIAL_H