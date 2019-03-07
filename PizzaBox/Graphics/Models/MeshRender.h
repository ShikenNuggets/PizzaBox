#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "Model.h"
#include "Graphics/Materials/MeshMaterial.h"
#include "Object/Component.h"

namespace PizzaBox{
	class MeshRender : public Component{
	public:
		MeshRender(const std::string& modelName_);
		MeshRender(const std::string modelName_, MeshMaterial* material_);
		MeshRender(const std::string modelName_, const std::string textureName_);
		MeshRender(const std::string& modelName_, const std::vector<MeshMaterial*>& materials_);
		~MeshRender();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(Camera* camera_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight);
		void SetMaterial(MeshMaterial* material_, unsigned int index_ = 0);
	private:
		std::string modelName;
		Model* model;
		std::vector<MeshMaterial*> materials;
	};
}

#endif //!MESH_RENDER_H