#ifndef UNIFORM_H
#define UNIFORM_H

#include <glew.h>

#include "../Shader.h"

namespace PizzaBox{
	class Uniform{
	public:
		Uniform(Shader* shader_, std::string name_);

		GLuint id;
	};
}

#endif //!UNIFORM_H