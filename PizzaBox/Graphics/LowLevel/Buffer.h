#ifndef BUFFER_H
#define BUFFER_H

#include <glew.h>

namespace PizzaBox{
	class Buffer{
	public:
		Buffer(GLenum type_);
		~Buffer();

		GLuint id;
		GLenum bufferType;

		void Bind();
		void Unbind();

		void SetBufferData(unsigned int size_, const void* data_, GLenum usage_);
	};
}

#endif //!BUFFER_H