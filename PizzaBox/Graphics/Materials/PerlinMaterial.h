#ifndef PERLIN_MATERIAL_H
#define PERLIN_MATERIAL_H

#include "MeshMaterial.h"
#include "Graphics/Texture.h"

namespace PizzaBox{
	class PerlinMaterial : public MeshMaterial{
	public:
		PerlinMaterial(const std::string& diffMap_, const std::string& specMap_ = "", const std::string& normalMap_ = "", float shiny_ = 32.0f, float speedMult_ = 5.0f, float offsetMult_ = 25.0f, bool textureisMoving_ = true);
		virtual ~PerlinMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		void Update() override;
		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights_) const;

		inline void SetTextureScale(float scale_){ textureScale = scale_; }

	private:
		bool textureIsMoving;
		float shininess;
		float time;
		float speedMult;
		float offsetMult;
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		Texture* normalMap;
		float textureScale;
		GLuint noiseTexture;

	};
}

#endif //!PERLIN_MATERIAL_H