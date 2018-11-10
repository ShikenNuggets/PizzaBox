#ifndef MESH_H
#define MESH_H

#include <vector>

#include <glew.h>

#include "MeshReductionAlgorithm/Vertex.h"

namespace PizzaBox{
	class Mesh{
	public:
		Mesh(std::vector<Vertex>& vertList_, std::vector<unsigned int>& indices);
		~Mesh();

		std::vector<Vertex> vertexList; 
		std::vector<unsigned int> indices;

		void Render() const;
	private:
		GLuint VAO, VBO, EBO; //VAO: Vertex Array Object / VBO: Vertex Buffer Object

		void GenerateBuffers();
	};
}

#endif //!MESH_H