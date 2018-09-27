#ifndef MESH_MATERIAL_H
#define MESH_MATERIAL_H

#include "BaseMaterial.h"
#include "../Lighting/DirectionalLight.h"
#include "../Lighting/PointLight.h"
#include "../Lighting/SpotLight.h"
#include "../Camera.h"

namespace PizzaBox{
	class MeshMaterial : public BaseMaterial{
	public:
		MeshMaterial(const std::string shader_) : BaseMaterial(shader_) {}
		virtual ~MeshMaterial() override{}

		virtual bool Initialize() override = 0;
		virtual void Destroy() override = 0;

		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight) const = 0;
		
		virtual void PossibleUpdate() = 0;
	protected: 
	};
}

#endif //!MESH_MATERIAL_H