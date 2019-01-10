#include "Shader.h"

#include <string>

#include <glew.h>

#include "../Core/FileSystem.h"
#include "../Tools/Debug.h"
#include "../Math/Vector.h"
#include "../Graphics/Color.h"
#include "../Math/Matrix.h"
#include "Lighting/DirectionalLight.h"
#include "Lighting/PointLight.h"
#include "Lighting/SpotLight.h"
#include "LowLevel/Uniform.h"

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

Shader::Shader(std::string vertPath_, std::string fragPath_, const std::vector<std::string>& args_) : Resource(vertPath_), fragmentFileName(fragPath_), shader(0){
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
	if(shader != 0){
		glDeleteProgram(shader);
		shader = 0;
	}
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
	_ASSERT(glGetUniformLocation(Program(), uniformName_.c_str()) != -1);
	return glGetUniformLocation(Program(), uniformName_.c_str());
}

void Shader::BindInt(const Uniform& uniform_, int value_){
	BindInt(uniform_.id, value_);
}

void Shader::BindInt(GLuint uniformID_, int value_){
	glUniform1iv(uniformID_, 1, &value_);
}

void Shader::BindInt(const std::string uniformName_, int value_){
	BindInt(GetUniformID(uniformName_), value_);
}

void Shader::BindFloat(const Uniform& uniform_, float value_){
	BindFloat(uniform_.id, value_);
}

void Shader::BindFloat(GLuint uniformID_, float value_){
	glUniform1fv(uniformID_, 1, &value_);
}

void Shader::BindFloat(std::string uniformName_, float value_){
	BindFloat(GetUniformID(uniformName_), value_);
}

void Shader::BindVector2(GLuint uniformID_, const Vector2& value_) {
	glUniform2fv(uniformID_, 1, value_);
}

void Shader::BindVector2(std::string uniformName_, const Vector2& value_) {
	BindVector2(GetUniformID(uniformName_), value_);
}

void Shader::BindVector3(const Uniform& uniform_, const Vector3& value_){
	BindVector3(uniform_.id, value_);
}

void Shader::BindVector3(GLuint uniformID_, const Vector3& value_){
	glUniform3fv(uniformID_, 1, value_);
}

void Shader::BindVector3(std::string uniformName_, const Vector3& value_){
	BindVector3(GetUniformID(uniformName_), value_);
}

void Shader::BindColor(const Uniform& uniform_, const Color& value_){
	BindColor(uniform_.id, value_);
}

void Shader::BindColor(GLuint uniformID_, const Color& value_){
	glUniform4fv(uniformID_, 1, value_);
}

void Shader::BindColor(std::string uniformName_, const Color& value_){
	BindColor(GetUniformID(uniformName_), value_);
}

void Shader::BindMatrix3(const Uniform& uniform_, const Matrix3& value_){
	BindMatrix3(uniform_.id, value_);
}

void Shader::BindMatrix3(GLuint uniformID_, const Matrix3& value_){
	glUniformMatrix3fv(uniformID_, 1, GL_FALSE, value_);
}

void Shader::BindMatrix3(std::string uniformName_, const Matrix3& value_){
	BindMatrix3(GetUniformID(uniformName_), value_);
}

void Shader::BindMatrix4(const Uniform& uniform_, const Matrix4& value_){
	BindMatrix4(uniform_.id, value_);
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

void Shader::BindDirectionalLight(unsigned int id_, const DirectionalLight* light_){
	if(id_ >= dirUniforms.size()){
		GetDirUniforms(id_);
	}

	BindFloat(dirUniforms[id_].intensity.id, light_->GetIntensity());
	BindColor(dirUniforms[id_].lightColor.id, light_->GetColor());

	BindVector3(dirUniforms[id_].direction.id, light_->GetGameObject()->GetTransform()->GetForward());
	BindColor(dirUniforms[id_].ambient.id, light_->GetAmbient());
	BindColor(dirUniforms[id_].diffuse.id, light_->GetDiffuse());
	BindColor(dirUniforms[id_].specular.id, light_->GetSpecular());

	//BindFloat("directionalLights[" + std::to_string(id_) + "].lightIntensity", light_->GetIntensity());
	//BindColor(("directionalLights[" + std::to_string(id_) + "].lightColor").c_str(), light_->GetColor());

	//BindVector3(("directionalLights[" + std::to_string(id_) + "].direction").c_str(), light_->GetGameObject()->GetTransform()->GetForward());
	//BindColor(("directionalLights[" + std::to_string(id_) + "].ambient").c_str(), light_->GetAmbient());
	//BindColor(("directionalLights[" + std::to_string(id_) + "].diffuse").c_str(), light_->GetDiffuse());
	//BindColor(("directionalLights[" + std::to_string(id_) + "].specular").c_str(), light_->GetSpecular());
}

void Shader::BindPointLight(unsigned int id_, const PointLight* light_){
	if(id_ >= pointUniforms.size()){
		GetPointUniforms(id_);
	}

	BindFloat(pointUniforms[id_].intensity.id, light_->GetIntensity());
	BindColor(pointUniforms[id_].lightColor.id, light_->GetColor());

	BindVector3(pointUniforms[id_].position.id, light_->GetGameObject()->GlobalPosition());

	BindColor(pointUniforms[id_].ambient.id, light_->GetAmbient());
	BindColor(pointUniforms[id_].diffuse.id, light_->GetDiffuse());
	BindColor(pointUniforms[id_].specular.id, light_->GetSpecular());

	BindFloat(pointUniforms[id_].constant.id, light_->GetConstant());
	BindFloat(pointUniforms[id_].linear.id, light_->GetLinear());
	BindFloat(pointUniforms[id_].quadratic.id, light_->GetQuadratic());

	//BindFloat("pointLights[" + std::to_string(id_) + "].lightIntensity", light_->GetIntensity());
	//BindColor(("pointLights[" + std::to_string(id_) + "].lightColor").c_str(), light_->GetColor());

	//BindVector3(("pointLights[" + std::to_string(id_) + "].position").c_str(), light_->GetGameObject()->GlobalPosition());

	//BindColor(("pointLights[" + std::to_string(id_) + "].ambient").c_str(), light_->GetAmbient());
	//BindColor(("pointLights[" + std::to_string(id_) + "].diffuse").c_str(), light_->GetDiffuse());
	//BindColor(("pointLights[" + std::to_string(id_) + "].specular").c_str(), light_->GetSpecular());

	//BindFloat(("pointLights[" + std::to_string(id_) + "].constant").c_str(), light_->GetConstant());
	//BindFloat(("pointLights[" + std::to_string(id_) + "].linear").c_str(), light_->GetLinear());
	//BindFloat(("pointLights[" + std::to_string(id_) + "].quadratic").c_str(), light_->GetQuadratic());
}

void Shader::BindSpotLight(unsigned int id_, const SpotLight* light_){
	if(id_ >= spotUniforms.size()){
		GetSpotUniforms(id_);
	}

	BindFloat(spotUniforms[id_].intensity.id, light_->GetIntensity() * 1000.0f);
	BindColor(spotUniforms[id_].lightColor.id, light_->GetColor());

	BindVector3(spotUniforms[id_].position.id, light_->GetGameObject()->GlobalPosition());
	BindVector3(spotUniforms[id_].direction.id, light_->GetGameObject()->GetTransform()->GetForward());

	BindFloat(spotUniforms[id_].cutOff.id, light_->GetCutOff());
	BindFloat(spotUniforms[id_].outerCutOff.id, light_->GetOuterCutOff());

	BindColor(spotUniforms[id_].ambient.id, light_->GetAmbient());
	BindColor(spotUniforms[id_].diffuse.id, light_->GetDiffuse());
	BindColor(spotUniforms[id_].specular.id, light_->GetSpecular());

	BindFloat(spotUniforms[id_].constant.id, light_->GetConstant());
	BindFloat(spotUniforms[id_].linear.id, light_->GetLinear());
	BindFloat(spotUniforms[id_].quadratic.id, light_->GetQuadratic());

	//BindColor(("spotLights[" + std::to_string(id_) + "].ambient").c_str(), light_->GetAmbient());
	//BindColor(("spotLights[" + std::to_string(id_) + "].diffuse").c_str(), light_->GetDiffuse());
	//BindColor(("spotLights[" + std::to_string(id_) + "].specular").c_str(), light_->GetSpecular());

	//BindFloat(("spotLights[" + std::to_string(id_) + "].constant").c_str(), light_->GetConstant());
	//BindFloat(("spotLights[" + std::to_string(id_) + "].linear").c_str(), light_->GetLinear());
	//BindFloat(("spotLights[" + std::to_string(id_) + "].quadratic").c_str(), light_->GetQuadratic());
}

void Shader::GetDirUniforms(unsigned int amount_){
	for(unsigned int i = static_cast<unsigned int>(dirUniforms.size()); i <= amount_; i++){
		dirUniforms.push_back(DirUniform(this, i));
	}
}

void Shader::GetPointUniforms(unsigned int amount_){
	for(unsigned int i = static_cast<unsigned int>(pointUniforms.size()); i <= amount_; i++){
		pointUniforms.push_back(PointUniform(this, i));
	}
}

void Shader::GetSpotUniforms(unsigned int amount_){
	for(unsigned int i = static_cast<unsigned int>(spotUniforms.size()); i <= amount_; i++){
		spotUniforms.push_back(SpotUniform(this, i));
	}
}

DirUniform::DirUniform(Shader* shader_, unsigned int i_) :
	intensity(Uniform(shader_, "directionalLights[" + std::to_string(i_) + "].lightIntensity")),
	lightColor(Uniform(shader_, "directionalLights[" + std::to_string(i_) + "].lightColor")),
	direction(Uniform(shader_, "directionalLights[" + std::to_string(i_) + "].direction")),
	ambient(Uniform(shader_, "directionalLights[" + std::to_string(i_) + "].ambient")),
	diffuse(Uniform(shader_, "directionalLights[" + std::to_string(i_) + "].diffuse")),
	specular(Uniform(shader_, "directionalLights[" + std::to_string(i_) + "].specular")){
}

PointUniform::PointUniform(Shader* shader_, unsigned int i_) :
	intensity(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].lightIntensity")),
	lightColor(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].lightColor")),
	position(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].position")),
	ambient(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].ambient")),
	diffuse(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].diffuse")),
	specular(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].specular")),
	constant(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].constant")),
	linear(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].linear")),
	quadratic(Uniform(shader_, "pointLights[" + std::to_string(i_) + "].quadratic")){
}

SpotUniform::SpotUniform(Shader* shader_, unsigned int i_) :
	intensity(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].lightIntensity")),
	lightColor(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].lightColor")),
	position(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].position")),
	direction(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].direction")),
	cutOff(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].cutOff")),
	outerCutOff(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].outerCutOff")),
	ambient(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].ambient")),
	diffuse(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].diffuse")),
	specular(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].specular")),
	constant(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].constant")),
	linear(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].linear")),
	quadratic(Uniform(shader_, "spotLights[" + std::to_string(i_) + "].quadratic")){
}