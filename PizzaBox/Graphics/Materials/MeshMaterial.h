#ifndef MESH_MATERIAL_H
#define MESH_MATERIAL_H

#include "BaseMaterial.h"
#include "../Lighting/LightSource.h"
#include "../Camera.h"

namespace PizzaBox{
	class MeshMaterial : public BaseMaterial{
	public:
		MeshMaterial(const std::string shader_, bool lit_) : BaseMaterial(shader_), lit(lit_){}
		virtual ~MeshMaterial() override{}

		virtual bool Initialize() override = 0;
		virtual void Destroy() override = 0;

		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector <LightSource*>& lightList) const = 0;

		bool IsLit() const{ return lit; }
		void SetIsLit(bool lit_){ lit = lit_; }

	protected:
		bool lit;
	};
}

#endif //!MESH_MATERIAL_H