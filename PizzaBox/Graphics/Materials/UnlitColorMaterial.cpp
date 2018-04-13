#include "UnlitColorMaterial.h"

#include <glew.h>

#include "../../Resource/ResourceManager.h"
#include "../../Tools/Debug.h"

using namespace PizzaBox;

UnlitColorMaterial::UnlitColorMaterial(const Color color_) : MeshMaterial("UnlitColorShader"), color(color_){
}

UnlitColorMaterial::~UnlitColorMaterial(){
}

bool UnlitColorMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void UnlitColorMaterial::Destroy(){
	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void UnlitColorMaterial::Render(const Camera* camera_, const Matrix4& model_) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindColor("materialColor", color);

	/*GLuint projectionMatrixID = glGetUniformLocation(shader->Program(), "projectionMatrix");
	GLuint viewMatrixID = glGetUniformLocation(shader->Program(), "viewMatrix");
	GLuint modelMatrixID = glGetUniformLocation(shader->Program(), "modelMatrix");
	GLuint materialColorID = glGetUniformLocation(shader->Program(), "materialColor");

	glUniformMatrix4fv(projectionMatrixID, 1, GL_FALSE, camera_->GetProjectionMatrix());
	glUniformMatrix4fv(viewMatrixID, 1, GL_FALSE, camera_->GetViewMatrix());
	glUniformMatrix4fv(modelMatrixID, 1, GL_FALSE, model_);
	glUniform3fv(materialColorID, 1, color);*/
}