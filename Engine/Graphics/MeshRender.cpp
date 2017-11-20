#include "MeshRender.h"

#include "RenderEngine.h"
#include "../Math/Matrix3.h"
#include "../Tools/Debug.h"
#include "Model.h"
#include "../Resource/ResourceManager.h"

using namespace Vault;

MeshRender::MeshRender(std::string modelName_) : Component(), modelName(modelName_){
	//Make sure an actual filepath is passed in and not an empty string
	_ASSERT(path_ != "");
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(GameObject* go_){
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	if (ResourceManager::LoadResource<Model>(modelName) == nullptr) {
		Debug::LogError(modelName + " == nullptr");
		return false;
	}

	return true;
}

void MeshRender::Destroy(){
	gameObject = nullptr;
}
void MeshRender::Render(Shader* shader, Camera* camera){
	//Make sure we're getting a valid Shader and Camera pointer
	_ASSERT(shader != nullptr);
	_ASSERT(camera != nullptr);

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

	Vector3 lightPos = Vector3(0.0f, 15.0f, 20.0f);
	glUniform3fv(lightPosID, 1, lightPos);

	for(Mesh* mesh : ResourceManager::LoadResource<Model>(modelName)->subMesh){
		mesh->Render();
	}
}