#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "Model.h"
#include "Graphics/Materials/MeshMaterial.h"
#include "Object/Component.h"

namespace PizzaBox{
	class MeshRender : public Component{
	public:
		MeshRender(const std::string modelName_, MeshMaterial* material_);
		MeshRender(const std::string modelName_, const std::string textureName_);
		MeshRender(const std::string& modelName_, const Color& color_);
		~MeshRender();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(Camera* camera_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight);
		void SetMaterial(MeshMaterial* material_);
		inline Model* GetModel() { return model; }
	private:
		std::string modelName;
		Model* model;
		MeshMaterial* material;
	};
}

#endif //!MESH_RENDER_H