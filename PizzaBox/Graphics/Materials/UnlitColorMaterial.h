#ifndef UNLIT_COLOR_MATERIAL_H
#define UNLIT_COLOR_MATERIAL_H

#include "MeshMaterial.h"
#include "../Color.h"

namespace PizzaBox{
	class UnlitColorMaterial : public MeshMaterial{
	public:
		UnlitColorMaterial(const Color color_);
		virtual ~UnlitColorMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render(const Camera* camera_, const Matrix4& model_) const override;

	private:
		Color color;
	};
}

#endif //!UNLIT_COLOR_MATERIAL_H