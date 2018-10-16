#ifndef REFLECTIVE_MATERIAL_H
#define REFLECTIVE_MATERIAL_H

#include "MeshMaterial.h"
#include "../Texture.h"


namespace PizzaBox {
	class ReflectiveMaterial : public MeshMaterial {
	public:
		ReflectiveMaterial(GLuint SkyBoxTexture_ = 0,bool isReflective_=true, float refractionIndex_=1.33f);
		virtual ~ReflectiveMaterial() override;
		virtual bool Initialize() override;
		virtual void Destroy() override;
		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight) const;
		
		
		//-----------------REFRACTION INDEX-----------------
		static const float air;
		static const float water;
		static const float ice;
		static const float glass;
		static const float diamond;
		
	protected:
		
	GLuint SkyboxTexture;
	float refractionIndex;
	bool isReflective;
	

	};

}
#endif
