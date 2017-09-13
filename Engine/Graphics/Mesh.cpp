#include "Mesh.h"
using namespace Vault;

Mesh::Mesh(std::vector<Vertex>* vertList_, std::vector<Vector3>* norm_, std::vector<Vector2>* uvcoords_)
	: normals(std::vector<Vector3>()), uvCoords(std::vector<Vector2>()), vertexList(std::vector<Vertex>()) {

	vertexList = *vertList_;
	normals = *norm_;
	uvCoords = *uvcoords_;

	GenerateBuffers();
}

Mesh::~Mesh() {
	//Delete the VAO & VBO from the GPU and clear their data
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

void Mesh::GenerateBuffers() {

	//Generate the VAO & VBO
	//Pass in the VAO & VBO variable as a pointer to be filled by the GPU
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	//Bind the VAO and VBO to the GPU to activate them for use
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	//Fills VBO 
	//(type of Buffer, size [], pointer to first item, type of draw call)
	glBufferData(GL_ARRAY_BUFFER, vertexList.size() * sizeof(Vertex), &vertexList[0], GL_STATIC_DRAW);

	int verticiesID = 0;
	int normalsID = 1;
	int uvCoordsID = 2;

	//POSITION
	glEnableVertexAttribArray(verticiesID);
	glVertexAttribPointer(verticiesID, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)0);			

	//COLOR
	glEnableVertexAttribArray(normalsID);
	glVertexAttribPointer(normalsID, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, color));		

	glEnableVertexAttribArray(uvCoordsID);
	glVertexAttribPointer(uvCoordsID, 2, GL_FLOAT, GL_FALSE, 0, (GLvoid*)(vertexList.size() * (sizeof(Vector3)) + vertexList.size() * (sizeof(Vector3))));
	//Clear the vertex array and the buffer so no one else can access it or push to it
	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Mesh::Render(Camera* camera_, GLuint shader_, Vault::Matrix4 modelMatrix_)const {
	//Bind the VAO that you want to use for drawing
	glBindVertexArray(VAO);

	//Draw the array stored in the bound VAO
	glDrawArrays(GL_TRIANGLES, 0, vertexList.size());

	//Clear the vertex array for future use
	glBindVertexArray(0);
}