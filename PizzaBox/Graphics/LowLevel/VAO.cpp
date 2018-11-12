#include "VAO.h"

#include "../Vertex.h"

using namespace PizzaBox;

VAO::VAO(){
	glGenVertexArrays(1, &id);
}

VAO::~VAO(){
	glDeleteVertexArrays(1, &id);
}

void VAO::Bind(){
	glBindVertexArray(id);
}

void VAO::Unbind(){
	glBindVertexArray(0);
}

void VAO::SetupVertexAttribute(unsigned int id_, unsigned int num_, unsigned int offset_){
	glVertexAttribPointer(id_, num_, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offset_);
	glEnableVertexAttribArray(id_);
}