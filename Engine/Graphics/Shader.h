#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include <glew.h>
namespace Vault {
	class Shader {

	public:
		Shader(std::string vertexPath_, std::string fragmentPath_);
		~Shader();
		GLuint GetShaderProgram();
		void Use();

	private:
		GLuint shaderProgram;
	};
}
#endif // !SHADER_H
