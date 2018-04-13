#ifndef MESH_MATERIAL_H
#define MESH_MATERIAL_H

#include "BaseMaterial.h"

#include "../Camera.h"

namespace PizzaBox{
	class MeshMaterial : public BaseMaterial{
	public:
		MeshMaterial(const std::string shader_) : BaseMaterial(shader_){}
		virtual ~MeshMaterial() override{}

		virtual bool Initialize() override = 0;
		virtual void Destroy() override = 0;

		virtual void Render(const Camera* camera_, const Matrix4& model_) const = 0;
	};
}

#endif //!MESH_MATERIAL_H