#include "Shader.h"

#include <string>

#include <glew.h>

#include "../Core/FileSystem.h"
#include "../Tools/Debug.h"
#include "../Math/Vector.h"
#include "../Graphics/Color.h"
#include "../Math/Matrix.h"

using namespace PizzaBox;

//Vertex and Fragment Shader filenames, then the number of attributes (in pairs)
//The pair consists of an index and a name
Shader::Shader(std::string vertPath_, std::string fragPath_) : Resource(vertPath_), fragmentFileName(fragPath_), shader(0){
	_ASSERT(FileSystem::FileExists(fileName));
	_ASSERT(FileSystem::FileExists(fragmentFileName));
}

Shader::Shader(std::string vertPath_, std::string fragPath_, int numAttributes_, ...) : Resource(vertPath_), fragmentFileName(fragPath_), shader(0){
	_ASSERT(FileSystem::FileExists(fileName));
	_ASSERT(FileSystem::FileExists(fragmentFileName));
}

Shader::Shader(std::string vertPath_, std::string fragPath_, const std::vector<std::string>& args_) : Resource(vertPath_), fragmentFileName(fragPath_){
	_ASSERT(FileSystem::FileExists(fileName));
	_ASSERT(FileSystem::FileExists(fragmentFileName));
}

Shader::~Shader(){
}

bool Shader::Load(){
	std::string vString = FileSystem::ReadFileToString(fileName);
	std::string fString = FileSystem::ReadFileToString(fragmentFileName);

	if(vString.empty() || fString.empty()){
		Debug::LogError("Could not load shader files!", __FILE__, __LINE__);
		return false;
	}

	//Our shader code needs to be stored in a const char* to be passed to OpenGL
	const char* vsText = vString.c_str();
	const char* fsText = fString.c_str();

	//GL_VERTEX_SHADER and GL_FRAGMENT_SHADER are defined in glew.h
	GLuint vertShader = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragShader = glCreateShader(GL_FRAGMENT_SHADER);

	//Check for errors
	if(vertShader == 0 || fragShader == 0){
		Debug::LogError("Can't create a new shader!", __FILE__, __LINE__);
		return false;
	}

	glShaderSource(vertShader, 1, &vsText, 0);
	glShaderSource(fragShader, 1, &fsText, 0);

	glCompileShader(vertShader);
	//Check for errors
	GLint status;
	glGetShaderiv(vertShader, GL_COMPILE_STATUS, &status);
	if(status == GL_FALSE){
		Debug::LogError("VERT: " + GetShaderLog(vertShader));
		return false;
	}

	glCompileShader(fragShader);
	//Check for errors
	glGetShaderiv(fragShader, GL_COMPILE_STATUS, &status);
	if(status == GL_FALSE){
		Debug::LogError("FRAG: " + GetShaderLog(fragShader));
		return false;
	}

	shader = glCreateProgram();
	glAttachShader(shader, fragShader);
	glAttachShader(shader, vertShader);

	//--------------------------------------------------------------------------------------------------------

	glLinkProgram(shader);
	/// Check for errors
	glGetProgramiv(shader, GL_LINK_STATUS, &status);
	if(status == GL_FALSE){
		Debug::LogError(GetShaderLog(shader));
		return false;
	}

	glDeleteShader(fragShader);
	glDeleteShader(vertShader);
	glDetachShader(shader, fragShader);
	glDetachShader(shader, vertShader);

	//--------------------------------------------------------------------------------------------------------

	int count;
	glGetProgramiv(shader, GL_ACTIVE_UNIFORMS, &count);
	Debug::Log("There are " + std::to_string(count) + " active uniforms on shader " + fileName, __FILE__, __LINE__);

	return true;
}

void Shader::Unload(){
	glDeleteProgram(shader);
	shader = 0;
}

std::string Shader::GetShaderLog(GLuint shader_){
	std::string errorLog;

	GLsizei errorLogSize = 0;
	glGetProgramiv(shader_, GL_INFO_LOG_LENGTH, &errorLogSize);
	errorLog.resize(errorLogSize);
	glGetProgramInfoLog(shader_, errorLogSize, &errorLogSize, &errorLog[0]);

	return errorLog;
}

unsigned int Shader::Program() const{
	return shader;
}

void Shader::Use(){
	glUseProgram(shader);
}

void Shader::Unbind(){
	glUseProgram(0);
}

GLuint Shader::GetUniformID(std::string uniformName_) const{
	return glGetUniformLocation(Program(), uniformName_.c_str());
}

void Shader::BindInt(GLuint uniformID_, int value_){
	glUniform1iv(uniformID_, 1, &value_);
}

void Shader::BindInt(const std::string uniformName_, int value_){
	BindInt(GetUniformID(uniformName_), value_);
}

void Shader::BindFloat(GLuint uniformID_, float value_){
	glUniform1fv(uniformID_, 1, &value_);
}

void Shader::BindFloat(std::string uniformName_, float value_){
	BindFloat(GetUniformID(uniformName_), value_);
}

void Shader::BindVector3(GLuint uniformID_, const Vector3& value_){
	glUniform3fv(uniformID_, 1, value_);
}

void Shader::BindVector3(std::string uniformName_, const Vector3& value_){
	BindVector3(GetUniformID(uniformName_), value_);
}

void Shader::BindColor(GLuint uniformID_, const Color& value_){
	glUniform4fv(uniformID_, 1, value_);
}

void Shader::BindColor(std::string uniformName_, const Color& value_){
	BindColor(GetUniformID(uniformName_), value_);
}

void Shader::BindMatrix3(GLuint uniformID_, const Matrix3& value_){
	glUniformMatrix3fv(uniformID_, 1, GL_FALSE, value_);
}

void Shader::BindMatrix3(std::string uniformName_, const Matrix3& value_){
	BindMatrix3(GetUniformID(uniformName_), value_);
}

void Shader::BindMatrix4(GLuint uniformID_, const Matrix4& value_){
	glUniformMatrix4fv(uniformID_, 1, GL_FALSE, value_);
}

void Shader::BindMatrix4(std::string uniformName_, const Matrix4& value_){
	BindMatrix4(GetUniformID(uniformName_), value_);
}

void Shader::BindTexture(int textureNumber_, GLuint textureID_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID_);
	glDisable(GL_TEXTURE_2D);
}

void Shader::BindCubeMap(int textureNumber_, GLuint textureID_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_CUBE_MAP);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID_);
	glDisable(GL_TEXTURE_CUBE_MAP);
}

void Shader::UnbindTexture(int textureNumber_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_TEXTURE_2D);
}

void Shader::UnbindCubeMap(int textureNumber_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_CUBE_MAP);
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	glDisable(GL_TEXTURE_CUBE_MAP);
}