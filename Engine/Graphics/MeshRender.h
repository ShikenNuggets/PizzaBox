#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Object/Component.h"
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include "Texture.h"

namespace Vault{
	class MeshRender : public Component{
	public:
		explicit MeshRender(std::string modelName_, std::string textureName_ = "");
		~MeshRender();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(Shader* shader, Camera* camera);

	private:
		bool hasTexture;
		std::string modelName;
		std::string textureName;
		Model* model;
		Texture* texture;
	};
}

#endif //!MESH_RENDER_H