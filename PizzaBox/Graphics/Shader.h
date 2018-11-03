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
		Shader(std::string vsFilename, std::string fsFilename, int numAttributes, ...);
		Shader(std::string vertexPath_, std::string fragPath_, std::vector<std::string>& args_);
		~Shader();

		bool Load() override;
		void Unload() override;

		unsigned int Program() const;
		void Use();

		GLuint GetUniformID(std::string value_) const;
		void BindInt(std::string uniformName_, int value_);
		void BindFloat(std::string uniformName_, float value_);
		void BindVector3(std::string uniformName_, const Vector3& value_);
		void BindColor(std::string uniformName_, const Color& value_);
		void BindMatrix3(std::string uniformName_, const Matrix3& value_);
		void BindMatrix4(std::string uniformName_, const Matrix4& value_);
		void BindTexture(int textureNumber_, GLuint textureID);
		void BindCubeMap(int textureNumber_, GLuint textureID_);
		void UnbindTexture(int textureNumber_);
		void UnbindCubeMap(int textureNumber_);

	private:
		bool ReadCompileAttach(std::string vsFilename, std::string fsFilename);
		bool Link();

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