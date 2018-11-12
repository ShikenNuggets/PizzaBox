#include "Buffer.h"

using namespace PizzaBox;

Buffer::Buffer(GLenum type_) : bufferType(type_){
	glGenBuffers(1, &id);
}

Buffer::~Buffer(){
}

void Buffer::Bind(){
	glBindBuffer(bufferType, id);
}

void Buffer::Unbind(){
	glBindBuffer(bufferType, 0);
}

void Buffer::SetBufferData(unsigned int size_, const void* data_, GLenum usage_){
	glBufferData(bufferType, size_, data_, usage_);
}