#ifndef ANIM_MESH_RENDER_H
#define ANIM_MESH_RENDER_H

#include <string>

#include "AnimModel.h"
#include "../Graphics/Camera.h"
#include "../Graphics/Color.h"
#include "../Graphics/Lighting/DirectionalLight.h"
#include "../Graphics/Lighting/PointLight.h"
#include "../Graphics/Lighting/SpotLight.h"
#include "../Graphics/Materials/MeshMaterial.h"
#include "../Object/Component.h"

namespace PizzaBox{
	class AnimMeshRender : public Component{
	public:
		AnimMeshRender(const std::string& modelName_, const std::string& textureName_);
		AnimMeshRender(const std::string& modelName_, const Color& textureName_);
		virtual ~AnimMeshRender() override;

		virtual bool Initialize(GameObject* go_) override;
		virtual void Destroy() override;

		void Update(float deltaTime_);
		void Render(Camera* camera_, const std::vector<DirectionalLight*>& dirLights, const std::vector<PointLight*>& pointLights, const std::vector<SpotLight*>& spotLights) const;

		void SetMaterial(MeshMaterial* material_);

	private:
		std::string modelName;
		AnimModel* model;
		MeshMaterial* material;
	};
}

#endif //!ANIM_MESH_RENDER_H