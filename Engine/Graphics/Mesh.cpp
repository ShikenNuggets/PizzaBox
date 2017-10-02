#include "Mesh.h"

using namespace Vault;

Mesh::Mesh(std::vector<Vector3> vertList_, std::vector<Vector3> norm_, std::vector<Vector2> uvcoords_)
	: normals(std::vector<Vector3>()), uvCoords(std::vector<Vector2>()), vertexList(std::vector<Vector3>()){

	this->vertexList = vertList_;
	this->normals = norm_;
	this->uvCoords = uvcoords_;

	this->GenerateBuffers();
}

Mesh::~Mesh(){
	//Delete the VAO & VBO from the GPU and clear their data
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

void Mesh::GenerateBuffers(){
	#define VERTEX_LENGTH 	(vertexList.size() * (sizeof(Vector3))) 
	#define NORMAL_LENGTH 	(vertexList.size() * (sizeof(Vector3))) 
	#define TEXCOORD_LENGTH (vertexList.size() * (sizeof(Vector2)))

	/// Create and initialize vertex buffer object VBO
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, VERTEX_LENGTH + NORMAL_LENGTH + TEXCOORD_LENGTH, NULL, GL_STATIC_DRAW);

	/// assigns the addr of "points" to be the beginning of the array buffer "sizeof(points)" in length
	glBufferSubData(GL_ARRAY_BUFFER, 0, VERTEX_LENGTH, &vertexList[0]);
	/// assigns the addr of "normals" to be "sizeof(points)" offset from the beginning and "sizeof(normals)" in length  
	glBufferSubData(GL_ARRAY_BUFFER, VERTEX_LENGTH, NORMAL_LENGTH, &normals[0]);
	/// assigns the addr of "texCoords" to be "sizeof(points) + sizeof(normals)" offset from the beginning and "sizeof(texCoords)" in length  
	glBufferSubData(GL_ARRAY_BUFFER, VERTEX_LENGTH + NORMAL_LENGTH, TEXCOORD_LENGTH, &uvCoords[0]);

	int verticiesID = 0;
	int normalsID = 1;
	int uvCoordsID = 2;

	glEnableVertexAttribArray(verticiesID);
	glVertexAttribPointer(verticiesID, 3, GL_FLOAT, GL_FALSE, 0, (GLvoid*)(0));
	glEnableVertexAttribArray(normalsID);
	glVertexAttribPointer(normalsID, 3, GL_FLOAT, GL_FALSE, 0, (GLvoid*)(VERTEX_LENGTH));
	glEnableVertexAttribArray(uvCoordsID);
	glVertexAttribPointer(uvCoordsID, 2, GL_FLOAT, GL_FALSE, 0, (GLvoid*)(VERTEX_LENGTH + NORMAL_LENGTH));

	glBindBuffer(GL_ARRAY_BUFFER, 0); /// Unbinds the buffer by setting it to zero   
	glBindVertexArray(0); // Disable the VBO  
	glEnableVertexAttribArray(0); // Disable the VAO

	#undef VERTEX_LENGTH
	#undef NORMAL_LENGTH
	#undef TEXCOORD_LENGTH
}

void Mesh::Render() const{
	//Bind the VAO that you want to use for drawing
	glBindVertexArray(VAO);

	//Render the array stored in the bound VAO
	glDrawArrays(GL_TRIANGLES, 0, vertexList.size());

	//Clear the vertex array for future use
	glBindVertexArray(0);
}
