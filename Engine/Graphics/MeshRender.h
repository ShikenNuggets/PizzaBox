#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Object/Component.h"
#include "Mesh.h"

namespace Vault{
	class MeshRender : public Component{
	public:
		explicit MeshRender(std::string modelName_);
		~MeshRender();

		bool Initialize(GameObject* go_);
		void Destroy();

		void Render(Shader* shader, Camera* camera);
	private:
		std::string modelName;
	};
}

#endif //!MESH_RENDER_H