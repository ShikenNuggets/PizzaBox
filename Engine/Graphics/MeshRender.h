#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "Mesh.h"
//#include "Material.h"
#include "../Object/Transform.h"
#include "../Object/Component.h"

namespace Vault{
	class MeshRender : public Component {
	public:
		MeshRender(std::string path_);
		~MeshRender();

		bool Initialize(GameObject* go_);
		void Destroy();
		bool LoadMesh(const char* filename);
		void Render(Shader* shader);
	private:
		std::vector<Mesh*> subMesh;
		Matrix4 viewMatrix;
		std::string filePath;
	};
}

#endif //!MESH_RENDER_H