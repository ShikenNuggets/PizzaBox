#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Object/Component.h"
#include "Model.h"
#include "Materials/MeshMaterial.h"

namespace PizzaBox{
	class MeshRender : public Component{
	public:
		MeshRender(const std::string modelName_, MeshMaterial* material_);
		MeshRender(const std::string modelName_, const std::string textureName_);
		~MeshRender();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(Camera* camera_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight);
		void SetMaterial(MeshMaterial* material_);
		
		Model* GetModel() { return model; }
	private:
		std::string modelName;
		Model* model;
		MeshMaterial* material;
	};
}

#endif //!MESH_RENDER_H