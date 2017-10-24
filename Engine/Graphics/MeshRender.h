#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Object/Component.h"
#include "Shader.h"
#include "Mesh.h"
#include "Camera.h"

namespace Vault{
	class MeshRender : public Component{
	public:
		explicit MeshRender(std::string path_);
		~MeshRender();

		bool Initialize(GameObject* go_);
		void Destroy();

		bool LoadMesh(std::string filePath_);
		void Render(Shader* shader, Camera* camera);
	private:
		std::vector<Mesh*> subMesh;
		std::string filePath;
	};
}

#endif //!MESH_RENDER_H