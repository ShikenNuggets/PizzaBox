#ifndef TEXTURED_MATERIAL_H
#define TEXTURED_MATERIAL_H

#include "MeshMaterial.h"
#include "../Texture.h"

namespace PizzaBox{
	class TexturedMaterial : public MeshMaterial{
	public:
		TexturedMaterial(const std::string diffMap_, const std::string specMap_ = "", const float shiny_ = 32.0f);
		virtual ~TexturedMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights_) const;

		Texture* GetDiffuseMap(){ return diffuseMap; }
		Texture* GetSpecularMap(){ return specularMap; }
		float GetShininess(){ return shininess; }

		void SetShininess(const float s_){ shininess = s_; }

	private:
		std::string diffuseMapName;
		std::string specularMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		float shininess;

		GLuint projectionMatrixID;
		GLuint viewMatrixID;
		GLuint modelMatrixID;
		GLuint normalMatrixID;
		GLuint viewPosID;
		GLuint baseAmbientID;
		GLuint dirLightCountID;
		GLuint pointLightCountID;
		GLuint spotLightCountID;
		GLuint materialShininessID;
	};
}

#endif // !TEXTURED_MATERIAL_H