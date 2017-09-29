#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Transform.h"
#include "Mesh.h"
#include "../Component.h"
#include "Material.h"

namespace Vault{
	class MeshRender : public Component{
	public:
		MeshRender(/*Material material_*/);
		~MeshRender();

		bool Initialize();
		void Destroy();
		bool LoadMesh(const char* filename);
		void Input(Transform* transform);
		void Update(Transform* transform);
		void Render(Transform* transform, Shader* shader);
	private:
		Matrix4 modelMatrix;
		std::vector<Mesh*> subMesh;
		Material material;
	};
}

#endif //!MESH_RENDER_H