#ifndef VAO_H
#define VAO_H

#include <glew.h>

namespace PizzaBox{
	class VAO{
	public:
		VAO();
		~VAO();

		GLuint id;

		void Bind();
		void Unbind();

		void SetupVertexAttribute(unsigned int id_, unsigned int num_, const GLvoid* offset_);
	};
}

#endif //!VAO_H