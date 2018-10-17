#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <vector>

#include "../Resource/Resource.h"

//Forward Declaration
typedef unsigned int GLuint;

namespace PizzaBox{
	//Forward Declarations
	struct Vector3;
	struct Color;
	class Matrix3;
	class Matrix4;

	class Shader : public Resource{
	public:
		Shader(const std::string vsFilename, const std::string fsFilename, int numAttributes, ...);
		Shader(std::string vertexPath_, std::string fragPath_, std::vector<std::string>& args_);
		~Shader();

		bool Load() override;
		void Unload() override;

		unsigned int Program() const;
		void Use();

		GLuint GetUniformID(const std::string value_) const;
		void BindInt(const std::string uniformName_, const int value_);
		void BindFloat(const std::string uniformName_, const float value_);
		void BindVector3(const std::string uniformName_, const Vector3& value_);
		void BindColor(const std::string uniformName_, const Color& value_);
		void BindMatrix3(const std::string uniformName_, const Matrix3& value_);
		void BindMatrix4(const std::string uniformName_, const Matrix4& value_);
		void BindTexture(const int textureNumber_, const GLuint textureID);
		void BindCubeMap(int textureNumber_, GLuint textureID_);
		void UnbindTexture(int textureNumber_);
		void UnbindCubeMap(int textureNumber_);

	private:
		const char* ReadTextFile(const char* fileName);
		void ReadCompileAttach(const std::string vsFilename, const std::string fsFilename);
		void Link();

		void ExploreUniforms();

		unsigned int shader;
		unsigned int vertShader;
		unsigned int fragShader;

		std::string fragmentFileName;

		std::vector<unsigned int> indexList;
		std::vector<std::string> names;

		unsigned int texturesBound;

		Shader(const Shader&) = delete;
		Shader(Shader&&) = delete;
		Shader& operator = (const Shader&) = delete;
		Shader& operator = (Shader&&) = delete;
	};
}

#endif //!SHADER_H