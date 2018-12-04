#ifndef GRASS_MATERIAL_H

#define GRASS_MATERIAL_H



#include "MeshMaterial.h"
#include "../Texture.h"

namespace PizzaBox {
	class GrassMaterial : public MeshMaterial
	{
	public:
		GrassMaterial(const std::string diffMap_, const std::string specMap_ = "", const std::string normalMap_ = "", const float shiny_ = 32.0f, const float x_sway_ = 0.5f, const float _ =0.3f,const float z_sway_ =0.1f,const float frequency_ = 0.025f);
		virtual ~GrassMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights_) const;

		Texture* GetDiffuseMap() { return diffuseMap; }
		Texture* GetSpecularMap() { return specularMap; }
		Texture* GetNormalMap() { return normalMap; }
		float GetShininess() { return shininess; }

		void SetShininess(const float s_) { shininess = s_; }
		void Update() override;
	private:
		float x_sway;
		float y_sway;
		float z_sway;
		float frequency;
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		Texture* normalMap;
		float shininess;
		Uniform* timeID;
		float time;
		Uniform* projectionMatrixID;
		Uniform* viewMatrixID;
		Uniform* modelMatrixID;
		Uniform* normalMatrixID;
		Uniform* viewPosID;
		Uniform* baseAmbientID;
		Uniform* dirLightCountID;
		Uniform* pointLightCountID;
		Uniform* spotLightCountID;
		Uniform* materialShininessID;
		Uniform* x_swayID;
		Uniform* y_swayID;
		Uniform* z_swayID;
		Uniform* frequencyID;
		virtual void SetupUniforms() override;
		virtual void CleanupUniforms() override;
	};

}
#endif // !GRASS_MATERIAL_H