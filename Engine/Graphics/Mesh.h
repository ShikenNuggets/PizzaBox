#ifndef MESH_H
#define MESH_H

#include "Vertex.h"
#include "glew.h"
#include <vector>
#include "Camera.h"

namespace Vault{
	class Mesh{
	public:
		Mesh(std::vector<Vertex>* vertList_, std::vector<Vector3>* norm_, std::vector<Vector2>* uvcoords_);
		Mesh(); //just put this here so it would stop annoying me
		~Mesh();

		std::vector<Vertex> vertexList;
		std::vector<Vector3> normals;
		std::vector<Vector2> uvCoords;
		std::vector<GLuint> indices;

		void Draw() const;
	private:
		GLuint VAO, VBO;		//VBO: Vertex Buffer Object / VAO: Vertex Array Object
		void GenerateBuffers();
	};
}

#endif //!MESH_H