#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "Camera.h"
#include "../Transform.h"
#include "Material.h"
#include "RenderEngine.h"

#include <glew.h>
namespace Vault {
	class Shader {

	public:
		Shader(std::string vertexPath_, std::string fragmentPath_);
		~Shader();
		GLuint GetShaderProgram();
		void Bind();
		void UpdateUniforms(Transform transform, Material material);

	private:
		GLuint shaderProgram;
	};
}
#endif // !SHADER_H
