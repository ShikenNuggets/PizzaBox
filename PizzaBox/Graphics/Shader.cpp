#include "Shader.h"

#include <iostream>
#include <fstream>
#include <string>
#include <stdarg.h>

#include <glew.h>

#include "../Tools/Debug.h"
#include "../Math/Vector.h"
#include "../Graphics/Color.h"
#include "../Math/Matrix.h"

using namespace PizzaBox;

//Vertex and Fragment Shader filenames, then the number of attributes (in pairs)
//The pair consists of an index and a name
Shader::Shader(const std::string vsFilename, const std::string fsFilename, int numAttributes, ...) : Resource(vsFilename), fragmentFileName(fsFilename),
	indexList(std::vector<unsigned int>()), names(std::vector<std::string>()), texturesBound(0){
	va_list args;
	va_start(args, numAttributes);

	for(int i = 0; i < numAttributes; ++i){
		indexList.push_back(va_arg(args, int));
		names.push_back(va_arg(args, char*));
	}

	va_end(args);
}

Shader::Shader(const std::string vsFilename, const std::string fsFilename, std::vector<std::string>& args) : Resource(vsFilename), fragmentFileName(fsFilename),
indexList(std::vector<unsigned int>()), names(std::vector<std::string>()), texturesBound(0){
	for(unsigned int i = 0; i < args.size(); i++){
		indexList.push_back(i);
		names.push_back(args[i]);
	}
}

bool Shader::Load(){
	ReadCompileAttach(fileName, fragmentFileName);

	for(unsigned int i = 0; i < indexList.size(); i++){
		glBindAttribLocation(shader, indexList[i], names[i].c_str());
	}

	Link();
	ExploreUniforms();
	return true;
}

void Shader::Unload(){
	glDetachShader(shader, fragShader);
	glDetachShader(shader, vertShader);
	glDeleteShader(fragShader);
	glDeleteShader(vertShader);
	glDeleteProgram(shader);
}

void Shader::ReadCompileAttach(const std::string vsFilename, const std::string fsFilename){
	GLint status;
	shader = 0;
	vertShader = 0;
	fragShader = 0;

	try{
		const char* vsText = ReadTextFile(vsFilename.c_str());
		const char* fsText = ReadTextFile(fsFilename.c_str());

		if(vsText == NULL || fsText == NULL){
			return;
		}

		//GL_VERTEX_SHADER and GL_FRAGMENT_SHADER are defined in glew.h
		vertShader = glCreateShader(GL_VERTEX_SHADER);
		fragShader = glCreateShader(GL_FRAGMENT_SHADER);

		//Check for errors
		if(vertShader == 0 || fragShader == 0){
			std::string errorMsg("Can't create a new shader!");
			throw errorMsg;
		}

		glShaderSource(vertShader, 1, &vsText, 0);
		glShaderSource(fragShader, 1, &fsText, 0);

		glCompileShader(vertShader);
		//Check for errors
		glGetShaderiv(vertShader, GL_COMPILE_STATUS, &status);
		if(status == 0){
			GLsizei errorLogSize = 0;
			std::string errorLog = "VERT:\n";
			auto titleLength = errorLog.length();
			glGetShaderiv(vertShader, GL_INFO_LOG_LENGTH, &errorLogSize);
			errorLog.resize(titleLength + errorLogSize);
			glGetShaderInfoLog(vertShader, errorLogSize, &errorLogSize, &errorLog[titleLength]);
			throw errorLog;
		}

		glCompileShader(fragShader);
		//Check for errors
		glGetShaderiv(fragShader, GL_COMPILE_STATUS, &status);
		if(status == 0){
			GLsizei errorLogSize = 0;
			std::string errorLog = "FRAG:\n";
			auto titleLength = errorLog.length();
			glGetShaderiv(fragShader, GL_INFO_LOG_LENGTH, &errorLogSize);
			errorLog.resize(titleLength + errorLogSize);
			glGetShaderInfoLog(fragShader, errorLogSize, &errorLogSize, &errorLog[titleLength]);
			throw errorLog;
		}

		shader = glCreateProgram();
		glAttachShader(shader, fragShader);
		glAttachShader(shader, vertShader);

		if(vsText){
			delete[] vsText;
		}

		if(fsText){
			delete[] fsText;
		}

	}catch (std::string error){
		Debug::LogError(error, __FILE__, __LINE__);
	}

}

void Shader::Link(){
	GLint status;
	try{
		glLinkProgram(shader);
		/// Check for errors
		glGetProgramiv(shader, GL_LINK_STATUS, &status);
		if(status == 0){
			GLsizei errorLogSize = 0;
			std::string errorLog;
			glGetProgramiv(shader, GL_INFO_LOG_LENGTH, &errorLogSize);
			errorLog.resize(errorLogSize);
			glGetProgramInfoLog(shader, errorLogSize, &errorLogSize, &errorLog[0]);
			throw errorLog;
		}

	}catch(std::string error){
		Debug::LogError(error, __FILE__, __LINE__);
	}

}

unsigned int Shader::Program() const{
	return shader;
}

void Shader::Use(){
	glUseProgram(shader);
}

GLuint Shader::GetUniformID(const std::string uniformName_) const{
	return glGetUniformLocation(Program(), uniformName_.c_str());
}

void Shader::BindInt(const std::string uniformName_, const int value_){
	glUniform1iv(GetUniformID(uniformName_), 1, &value_);
}

void Shader::BindFloat(const std::string uniformName_, const float value_){
	glUniform1fv(GetUniformID(uniformName_), 1, &value_);
}

void Shader::BindVector3(const std::string uniformName_, const Vector3& value_){
	glUniform3fv(GetUniformID(uniformName_), 1, value_);
}

void Shader::BindColor(const std::string uniformName_, const Color& value_){
	glUniform4fv(GetUniformID(uniformName_), 1, value_);
}

void Shader::BindMatrix3(const std::string uniformName_, const Matrix3& value_){
	glUniformMatrix3fv(GetUniformID(uniformName_), 1, GL_FALSE, value_);
}

void Shader::BindMatrix4(const std::string uniformName_, const Matrix4& value_){
	glUniformMatrix4fv(GetUniformID(uniformName_), 1, GL_FALSE, value_);
}

void Shader::BindTexture(const int textureNumber_, const GLuint textureID_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID_);
	glDisable(GL_TEXTURE_2D);

	texturesBound++;
}

void Shader::BindCubeMap(int textureNumber_, GLuint textureID_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_CUBE_MAP);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID_);
	glDisable(GL_TEXTURE_CUBE_MAP);
	
	texturesBound++;
}

void Shader::UnbindTexture(int textureNumber_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_TEXTURE_2D);

	texturesBound--;
}

void Shader::UnbindCubeMap(int textureNumber_){
	glActiveTexture(textureNumber_);
	glEnable(GL_TEXTURE_CUBE_MAP);
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	glDisable(GL_TEXTURE_CUBE_MAP);

	texturesBound--;
}

//Read from a specified file and return a char array from the heap 
//The memory must be deleted within this class. It may not be the best way 
//to do this but it is all private and I did delete it! SSF
const char* Shader::ReadTextFile(const char *filename){
	char* buffer = NULL;
	std::ifstream file(filename, std::ios::binary);
	if(file.is_open()){									/// Open the file
		file.seekg(0, std::ios::end);					/// goto the end of the file
		int bufferSize = (int)file.tellg();				/// Get the length of the file
		if(bufferSize == 0){							/// If zero, bad file
			std::string errorMsg("Can't read shader file: ");
			std::string str2(filename);
			errorMsg += str2;
			throw errorMsg;								/// Bail out
		}
		buffer = new char[(int)(bufferSize + 1)];		/// Need to NULL terminate the array
		file.seekg(0, std::ios::beg);
		file.read(buffer, bufferSize);
		buffer[bufferSize] = '\0';						/// Add the NULL
		file.close();
	}else{
		std::string errorMsg("Can't open shader file!");
		Debug::LogError(filename + std::string(": ") + errorMsg, __FILE__, __LINE__);
	}

	return buffer;
}

void Shader::ExploreUniforms(){
	int count;
	GLsizei actualLen;
	GLint size;
	GLenum type;
	char *name;
	int maxUniLength;
	unsigned int loc;

	glGetProgramiv(shader, GL_ACTIVE_UNIFORMS, &count);
	Debug::Log("There are " + std::to_string(count) + " active uniforms", __FILE__, __LINE__);
	//printf("There are %d active Uniforms\n", count);

	/// get the length of the longest named uniform 
	glGetProgramiv(shader, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxUniLength);

	/// Create a little buffer to hold the uniform's name - old C memory call just for fun 
	name = (char *)malloc(sizeof(char) * maxUniLength);


	for (int i = 0; i < count; ++i) {
		/// Get the name of the ith uniform
		glGetActiveUniform(shader, i, maxUniLength, &actualLen, &size, &type, name);
		/// Get the (unsigned int) loc for this uniform
		loc = glGetUniformLocation(shader, name);

		//Debug::Log("\"" + std::string(name) + "\" loc:" + std::to_string(loc), __FILE__, __LINE__);
		//printf("\"%s\" loc:%d\n", name, loc);
	}

	free(name);
}

Shader::~Shader(){
	indexList.clear();
	indexList.shrink_to_fit();
	
	names.clear();
	names.shrink_to_fit();
}