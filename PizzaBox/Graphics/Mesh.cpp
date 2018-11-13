#include "Mesh.h"

using namespace PizzaBox;

Mesh::Mesh(const std::vector<Vertex>& verts_, const std::vector<unsigned int>& indices_) : vertices(verts_), indices(indices_){
	vertices.shrink_to_fit();
	indices.shrink_to_fit();

	GenerateBuffers();
}

Mesh::Mesh(const std::vector<Vector3>& vertList_, const std::vector<Vector3>& norm_, const std::vector<Vector2>& uvcoords_, const std::vector<unsigned int>& indices_) : vertices(std::vector<Vertex>()), indices(indices_){
	vertices.reserve(vertList_.size());
	for(unsigned int i = 0; i < vertList_.size(); i++){
		vertices.push_back(Vertex(vertList_[i], norm_[i], uvcoords_[i]));
	}

	vertices.shrink_to_fit();
	indices.shrink_to_fit();

	GenerateBuffers();
}

Mesh::~Mesh(){
	//Delete the VAO & VBO from the GPU and clear their data
	glDeleteBuffers(1, &EBO);
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);
}

void Mesh::GenerateBuffers(){
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);
	
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(0));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(sizeof(Vector3)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(sizeof(Vector3) + sizeof(Vector3)));
	glEnableVertexAttribArray(2);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Mesh::Render() const{
	//Bind the VAO that you want to use for drawing
	glBindVertexArray(VAO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	//Render the array stored in the bound VAO
	//glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertexList.size()));
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
	
	//Clear the vertex array for future use
	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
