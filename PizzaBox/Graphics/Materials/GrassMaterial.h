#ifndef GRASS_MATERIAL_H
#define GRASS_MATERIAL_H

#include "MeshMaterial.h"
#include "Graphics/Texture.h"

namespace PizzaBox{
	class GrassMaterial : public MeshMaterial{
	public:
		GrassMaterial(const std::string& diffMap_, const std::string& specMap_ = "", const std::string& normalMap_ = "", float shiny_ = 32.0f, float xSway_ = 0.5f, float ySway_ = 0.3f, float zSway_ = 0.1f, float frequency_ = 0.025f);
		virtual ~GrassMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Update() override;
		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights_) const;

		Texture* GetDiffuseMap() { return diffuseMap; }
		Texture* GetSpecularMap() { return specularMap; }
		Texture* GetNormalMap() { return normalMap; }
		float GetShininess() { return shininess; }

		void SetShininess(const float s_) { shininess = s_; }

	private:
		float xSway;
		float ySway;
		float zSway;
		float frequency;
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		Texture* normalMap;
		float shininess;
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
		Uniform* timeID;
		Uniform* xSwayID;
		Uniform* ySwayID;
		Uniform* zSwayID;
		Uniform* frequencyID;
		Uniform* fogColorID;
		Uniform* fogDensityID;
		Uniform* fogGradientID;

		virtual void SetupUniforms() override;
		virtual void CleanupUniforms() override;
	};
}

#endif //!GRASS_MATERIAL_H