#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glew.h>
//#include <map>
#include "Camera.h"
#include "../Transform.h"
#include "Material.h"

namespace Vault{
	class Shader{
	public:
		Shader(std::string vertexPath_, std::string fragmentPath_);
		~Shader();

		GLuint GetShaderProgram();
		void Bind();
		void UpdateUniforms(Transform transform, Material material);
		//void SetUniforms(std::string uniformName, float value);
		//void SetUniforms(std::string uniformName, Vector3 value);
		//void SetUniforms(std::string uniformName, Matrix4 value);
	private:
		GLuint shaderProgram;
		//std::map<std::string, int>uniforms;
	};
}

#endif //!SHADER_H