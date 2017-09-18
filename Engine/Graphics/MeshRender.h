#include "../Transform.h"
#include "Mesh.h"
#include "Shader.h"
#include "../Component.h"

#ifndef MESH_RENDER_H
#define MESH_RENDER_H
namespace Vault {
	class MeshRender : Component {
	private:
		Mesh mesh;
		Material material;
	public:
		MeshRender(Mesh mesh ,Material material_);
		~MeshRender();

		bool Initialize();
		void Destroy();
		void Input(Transform* transform);
		void Update(Transform* transform);
		void Render(Transform* transform, Shader* shader);
	};
}
#endif //!MESH_RENDER_H
