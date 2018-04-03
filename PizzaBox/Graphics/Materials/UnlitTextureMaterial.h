#ifndef UNLIT_TEXTURE_MATERIAL_H
#define UNLIT_TEXTURE_MATERIAL_H

#include "MeshMaterial.h"
#include "../Texture.h"

namespace PizzaBox{
	class UnlitTextureMaterial : public MeshMaterial{
	public:
		UnlitTextureMaterial(const std::string diffMap_);
		virtual ~UnlitTextureMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render(const Camera* camera_, const Matrix4& model_) const;

		Texture* GetDiffuseMap(){ return diffuseMap; }

	private:
		std::string diffuseMapName;
		Texture* diffuseMap;
	};
}

#endif //!UNLIT_TEXTURE_MATERIAL_H