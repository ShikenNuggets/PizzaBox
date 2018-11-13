#include "Mesh.h"

using namespace PizzaBox;

Mesh::Mesh(const std::vector<Vertex>& verts_, const std::vector<unsigned int>& indices_) : vertices(verts_), indices(indices_), vao(), vbo(GL_ARRAY_BUFFER), ebo(GL_ELEMENT_ARRAY_BUFFER){
	vertices.shrink_to_fit();
	indices.shrink_to_fit();

	GenerateBuffers();
}

Mesh::Mesh(const std::vector<Vector3>& vertList_, const std::vector<Vector3>& norm_, const std::vector<Vector2>& uvcoords_, const std::vector<unsigned int>& indices_) : vertices(std::vector<Vertex>()), indices(indices_), vao(), vbo(GL_ARRAY_BUFFER), ebo(GL_ELEMENT_ARRAY_BUFFER){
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
	//glDeleteBuffers(1, &ebo);
	//glDeleteBuffers(1, &vbo);
	//glDeleteVertexArrays(1, &vao);
}

void Mesh::GenerateBuffers(){
	//glGenVertexArrays(1, &vao);
	//glGenBuffers(1, &vbo);
	//glGenBuffers(1, &ebo);

	//glBindVertexArray(vao);
	vao.Bind();

	//glBindBuffer(GL_ARRAY_BUFFER, vbo);
	//glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);
	vbo.Bind();
	vbo.SetBufferData(vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	//glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);
	ebo.Bind();
	ebo.SetBufferData(indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(0));
	//glEnableVertexAttribArray(0);
	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(sizeof(Vector3)));
	//glEnableVertexAttribArray(1);
	//glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)(sizeof(Vector3) + sizeof(Vector3)));
	//glEnableVertexAttribArray(2);
	vao.SetupVertexAttribute(0, 3, sizeof(Vertex), (GLvoid*)(0));
	vao.SetupVertexAttribute(1, 3, sizeof(Vertex), (GLvoid*)(sizeof(Vector3)));
	vao.SetupVertexAttribute(2, 2, sizeof(Vertex), ((GLvoid*)(sizeof(Vector3) + sizeof(Vector3))));

	//glBindBuffer(GL_ARRAY_BUFFER, 0);
	//glBindVertexArray(0);
	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	vbo.Unbind();
	vao.Unbind();
	ebo.Unbind();
}

void Mesh::Render() const{
	//Bind the VAO that you want to use for drawing
	//glBindVertexArray(vao);
	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	vao.Bind();
	ebo.Bind();

	//Render the array stored in the bound VAO
	//glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertexList.size()));
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
	
	//Clear the vertex array for future use
	//glBindVertexArray(0);
	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	vao.Unbind();
	ebo.Unbind();
}
