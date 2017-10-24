#ifndef MESH_H
#define MESH_H

#include <vector>

#include <glew.h>

#include "../Math/Vector3.h"

namespace Vault{
	class Mesh{
	public:
		Mesh(std::vector<Vector3>& vertList_, std::vector<Vector3>& norm_, std::vector<Vector2>& uvcoords_);
		~Mesh();

		std::vector<Vector3> vertexList;
		std::vector<Vector3> normals;
		std::vector<Vector2> uvCoords;
		std::vector<GLuint> indices;

		void Render() const;
	private:
		GLuint VAO, VBO; //VAO: Vertex Array Object / VBO: Vertex Buffer Object
		void GenerateBuffers();
	};
}

#endif //!MESH_H