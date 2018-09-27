#ifndef WATER_MATERIAL_H
#define WATER_MATERIAL_H

#include "MeshMaterial.h"
#include "../Texture.h"
namespace PizzaBox {
	class WaterMaterial : public MeshMaterial {
	public:
		WaterMaterial(const std::string diffMap_, const std::string specMap_ = "", const std::string normalMap_ = "", const float shiny_ = 32.0f, const float waterHeight_ = 0.0f, const float waveAmount_ = 4.0f);
		virtual ~WaterMaterial() override;
		virtual bool Initialize() override;
		virtual void Destroy() override;
		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight) const; 

		void PossibleUpdate() override;
	private:
		float waterHeight;
		float waveLength;
		int waveAmount;
		float amplitude;
		float speed;
		Vector3 direction;
		float time;
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		Texture* normalMap;
		float shininess;

		
	};

}
#endif //!WATER_MATERIAl_H