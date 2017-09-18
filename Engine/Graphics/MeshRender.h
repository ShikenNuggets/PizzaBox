#ifndef MESH_RENDER_H
#define MESH_RENDER_H

#include "../Transform.h"
#include "Mesh.h"
#include "Shader.h"
#include "../Component.h"

namespace Vault{
	class MeshRender : Component{
	public:
		MeshRender(Mesh mesh, Material material_);
		~MeshRender();

		bool Initialize();
		void Destroy();
		void Input(Transform* transform);
		void Update(Transform* transform);
<<<<<<< HEAD
		void Render(Transform* transform, Shader* shader);
=======
		void Render(Transform* transform, Shader shader);
	private:
		Mesh mesh;
		Material material;
>>>>>>> 48fee56357b3c66e716c922cb111f273eb9a73f9
	};
}

#endif //!MESH_RENDER_H