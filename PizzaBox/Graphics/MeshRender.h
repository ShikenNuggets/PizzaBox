#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Object/Component.h"
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include "Material.h"

namespace PizzaBox{
	class MeshRender : public Component{
	public:
		explicit MeshRender(std::string modelName_, std::string textureName_ = "DefaultTexture", std::string specularName_ = "DefaultTexture");
		~MeshRender();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(Camera* camera);

		Material* GetMaterial() const;
		void SetMaterial(Material* material_);

	private:
		bool hasTexture;
		std::string modelName;
		std::string textureName;
		std::string specularName;
		Model* model;
		Material* material;
	};
}

#endif //!MESH_RENDER_H