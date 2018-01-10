#include "MeshRender.h"

#include "RenderEngine.h"
#include "../Math/Matrix3.h"
#include "../Tools/Debug.h"
#include "../Resource/ResourceManager.h"

using namespace Vault;

MeshRender::MeshRender(std::string modelName_, std::string textureName_) : Component(), hasTexture(true), modelName(modelName_), textureName(textureName_){
	if(textureName == ""){
		hasTexture = false;
	}
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(GameObject* go_){
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	model = ResourceManager::LoadResource<Model>(modelName);
	if(model == nullptr){
		Debug::LogError("Model was not loaded correctly");
		return false;
	}

	if(hasTexture){
		texture = ResourceManager::LoadResource<Texture>(textureName);
		if(texture == nullptr){
			Debug::LogError("Texture was not loaded correctly");
			return false;
		}
	}

	return true;
}

void MeshRender::Destroy(){
	ResourceManager::UnloadResource(modelName);
	model = nullptr;

	if(hasTexture){
		ResourceManager::UnloadResource(textureName);
		texture = nullptr;
	}

	gameObject = nullptr;
}

void MeshRender::Render(Shader* shader, Camera* camera){
	//Make sure we're getting a valid Shader and Camera pointer
	_ASSERT(shader != nullptr);
	_ASSERT(camera != nullptr);
	//Make sure we have a model to render
	_ASSERT(model != nullptr);

	Matrix4 modelMatrix = gameObject->GetTransform()->GetTransformation();
	//Get the locations of the uniforms
	GLuint projectionMatrixID = glGetUniformLocation(shader->Program(), "projectionMatrix");
	GLuint viewMatrixID = glGetUniformLocation(shader->Program(), "viewMatrix");
	GLuint modelMatrixID = glGetUniformLocation(shader->Program(), "modelMatrix");
	GLuint normalMatrixID = glGetUniformLocation(shader->Program(), "normalMatrix");
	GLuint lightPosID = glGetUniformLocation(shader->Program(), "lightPos");

	shader->Use();

	glUniformMatrix4fv(projectionMatrixID, 1, GL_FALSE, camera->GetProjectionMatrix());
	glUniformMatrix4fv(viewMatrixID, 1, GL_FALSE, camera->GetViewMatrix());
	Matrix3 normalMatrix = modelMatrix;
	glUniformMatrix3fv(normalMatrixID, 1, GL_FALSE, normalMatrix);

	glUniformMatrix4fv(modelMatrixID, 1, GL_FALSE, camera->GetViewMatrix() * modelMatrix);

	if(hasTexture){
		glBindTexture(GL_TEXTURE_2D, texture->TextureID());
	}

	Vector3 lightPos = Vector3(0.0f, 15.0f, 20.0f);
	glUniform3fv(lightPosID, 1, lightPos);

	for(Mesh* mesh : model->subMesh){
		mesh->Render();
	}
}