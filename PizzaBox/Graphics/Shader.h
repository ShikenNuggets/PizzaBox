#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <vector>

#include "../Resource/Resource.h"
#include "LowLevel/Uniform.h"

//Forward Declaration
typedef unsigned int GLuint;

namespace PizzaBox{
	//Forward Declarations
	struct Vector2;
	struct Vector3;
	struct Color;
	class Matrix3;
	class Matrix4;
	class DirectionalLight;
	class PointLight;
	class SpotLight;
	//class Uniform;
	struct DirUniform;
	struct PointUniform;
	struct SpotUniform;

	class Shader : public Resource{
	public:
		Shader(std::string vertPath_, std::string fragPath_);
		Shader(std::string vertPath_, std::string fragPath_, int numAttributes, ...);
		Shader(std::string vertPath_, std::string fragPath_, const std::vector<std::string>& args_);
		~Shader();

		bool Load() override;
		void Unload() override;

		unsigned int Program() const;
		void Use();
		void Unbind();

		GLuint GetUniformID(std::string value_) const;

		void BindInt(const Uniform& uniform, int value_);
		void BindInt(GLuint uniformID_, int value_);
		void BindInt(const std::string uniformName_, int value_);

		void BindFloat(const Uniform& uniform, float value_);
		void BindFloat(GLuint uniformID_, float value_);
		void BindFloat(std::string uniformName_, float value_);

		void BindVector2(GLuint uniformID_, const Vector2& value_);
		void BindVector2(std::string uniformName_, const Vector2& value_);

		void BindVector3(const Uniform& uniform, const Vector3& value_);
		void BindVector3(GLuint uniformID_, const Vector3& value_);
		void BindVector3(std::string uniformName_, const Vector3& value_);

		void BindColor(const Uniform& uniform, const Color& value_);
		void BindColor(GLuint uniformID_, const Color& value_);
		void BindColor(std::string uniformName_, const Color& value_);

		void BindMatrix3(const Uniform& uniform, const Matrix3& value_);
		void BindMatrix3(GLuint uniformID_, const Matrix3& value_);
		void BindMatrix3(std::string uniformName_, const Matrix3& value_);

		void BindMatrix4(const Uniform& uniform, const Matrix4& value_);
		void BindMatrix4(GLuint uniformID_, const Matrix4& value_);
		void BindMatrix4(std::string uniformName_, const Matrix4& value_);

		void BindTexture(int textureNumber_, GLuint textureID_);
		void BindCubeMap(int textureNumber_, GLuint textureID_);
		void UnbindTexture(int textureNumber_);
		void UnbindCubeMap(int textureNumber_);

		void BindDirectionalLight(unsigned int id_, const DirectionalLight* light_);
		void BindPointLight(unsigned int id_, const PointLight* light_);
		void BindSpotLight(unsigned int id_, const SpotLight* light_);

		static std::string GetShaderLog(GLuint shader_);

	private:
		std::string fragmentFileName;
		GLuint shader;

		std::vector<DirUniform> dirUniforms;
		std::vector<PointUniform> pointUniforms;
		std::vector<SpotUniform> spotUniforms;

		void GetDirUniforms(unsigned int amount_);
		void GetPointUniforms(unsigned int amount_);
		void GetSpotUniforms(unsigned int amount_);

		Shader(const Shader&) = delete;
		Shader(Shader&&) = delete;
		Shader& operator = (const Shader&) = delete;
		Shader& operator = (Shader&&) = delete;
	};

	struct DirUniform{
		DirUniform(Shader* shader_, unsigned int i_);

		Uniform intensity;
		Uniform lightColor;
		Uniform direction;
		Uniform ambient;
		Uniform diffuse;
		Uniform specular;
	};

	struct PointUniform{
		PointUniform(Shader* shader_, unsigned int i_);

		Uniform intensity;
		Uniform lightColor;
		Uniform position;
		Uniform ambient;
		Uniform diffuse;
		Uniform specular;
		Uniform constant;
		Uniform linear;
		Uniform quadratic;
	};

	struct SpotUniform{
		SpotUniform(Shader* shader_, unsigned int i_);

		Uniform intensity;
		Uniform lightColor;
		Uniform position;
		Uniform direction;
		Uniform cutOff;
		Uniform outerCutOff;
		Uniform ambient;
		Uniform diffuse;
		Uniform specular;
		Uniform constant;
		Uniform linear;
		Uniform quadratic;
	};
}

#endif //!SHADER_H