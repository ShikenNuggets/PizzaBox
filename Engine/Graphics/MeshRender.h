#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Object/Component.h"
#include "Shader.h"
#include "Camera.h"
#include "Model.h"

namespace Vault{
	class MeshRender : public Component{
	public:
		explicit MeshRender(std::string modelName_);
		~MeshRender();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(Shader* shader, Camera* camera);
	private:
		std::string modelName;
		Model* model;
	};
}

#endif //!MESH_RENDER_H