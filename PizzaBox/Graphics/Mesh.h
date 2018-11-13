#ifndef MESH_H
#define MESH_H

#include <vector>

#include <glew.h>

#include "../Math/Vector.h"
#include "Vertex.h"

namespace PizzaBox{
	class Mesh{
	public:
		Mesh(const std::vector<Vertex>& verts_, const std::vector<unsigned int>& indices_);
		Mesh(const std::vector<Vector3>& vertList_, const std::vector<Vector3>& norm_, const std::vector<Vector2>& uvcoords_, const std::vector<unsigned int>& indices_);
		~Mesh();

		std::vector<Vertex> vertices;
		std::vector<unsigned int> indices;

		void Render() const;
	private:
		GLuint VAO, VBO, EBO; //VAO: Vertex Array Object / VBO: Vertex Buffer Object / EBO: Element Buffer Object
		void GenerateBuffers();
	};
}

#endif //!MESH_H