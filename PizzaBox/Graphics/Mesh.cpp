#include "Mesh.h"

using namespace PizzaBox;

Mesh::Mesh(std::vector<Vector3>& vertList_, std::vector<Vector3>& norm_, std::vector<Vector2>& uvcoords_) : vertexList(vertList_), normals(norm_), uvCoords(uvcoords_), center(Vector3()){
	GenerateBuffers();
	for (Vector3 vec : vertexList) {
		center += vec;
	}
	center /= static_cast<float>(vertexList.size());
}

Mesh::~Mesh(){
	//Delete the VAO & VBO from the GPU and clear their data
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

void Mesh::GenerateBuffers(){
	#define VERTEX_LENGTH 	(vertexList.size() * (sizeof(Vector3))) 
	#define NORMAL_LENGTH 	(normals.size() * (sizeof(Vector3))) 
	#define UV_LENGTH		(uvCoords.size() * (sizeof(Vector2)))

	//Create and initialize vertex buffer object (VBO)
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, VERTEX_LENGTH + NORMAL_LENGTH + UV_LENGTH, NULL, GL_STATIC_DRAW);

	//Assigns the address of "vertexList" to be the beginning of the array buffer "sizeof(vertexList)" in length
	glBufferSubData(GL_ARRAY_BUFFER, 0, VERTEX_LENGTH, &vertexList[0]);
	//Assigns the address of "normals" to be "sizeof(vertexList)" offset from the beginning and "sizeof(normals)" in length  
	glBufferSubData(GL_ARRAY_BUFFER, VERTEX_LENGTH, NORMAL_LENGTH, &normals[0]);
	//Assigns the address of "uvCoords" to be "sizeof(vertexList) + sizeof(normals)" offset from the beginning and "sizeof(uvCoords)" in length  
	glBufferSubData(GL_ARRAY_BUFFER, VERTEX_LENGTH + NORMAL_LENGTH, UV_LENGTH, &uvCoords[0]);

	int verticiesID = 0;
	int normalsID = 1;
	int uvCoordsID = 2;

	glEnableVertexAttribArray(verticiesID);
	glVertexAttribPointer(verticiesID, 3, GL_FLOAT, GL_FALSE, 0, (GLvoid*)(0));
	glEnableVertexAttribArray(normalsID);
	glVertexAttribPointer(normalsID, 3, GL_FLOAT, GL_FALSE, 0, (GLvoid*)(VERTEX_LENGTH));
	glEnableVertexAttribArray(uvCoordsID);
	glVertexAttribPointer(uvCoordsID, 2, GL_FLOAT, GL_FALSE, 0, (GLvoid*)(VERTEX_LENGTH + NORMAL_LENGTH));

	glBindBuffer(GL_ARRAY_BUFFER, 0); //Unbinds the buffer
	glBindVertexArray(0); // Disable the VBO
	glEnableVertexAttribArray(0); // Disable the VAO

	//Undefine our macros so they can't be used outside of this function
	#undef VERTEX_LENGTH
	#undef NORMAL_LENGTH
	#undef UV_LENGTH
}

void Mesh::Render() const{
	//Bind the VAO that you want to use for drawing
	glBindVertexArray(VAO);
	//Render the array stored in the bound VAO
	glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertexList.size()));
	//Clear the vertex array for future use
	glBindVertexArray(0);
}
