#include "MeshRender.h"
#include "RenderEngine.h"
#include "../Math/Matrix3.h"
#include "../Tools/Debug.h"
#include "Model.h"
#include "../Resource/ResourceManager.h"
using namespace Vault;

MeshRender::MeshRender(std::string modelName_) : Component(), modelName(modelName_){
	if (ResourceManager::LoadResource<Model>(modelName) == nullptr) {
		Debug::LogError(modelName + " == nullptr");
	}
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(GameObject* go_){
	gameObject = go_;
	return true;
}

void MeshRender::Destroy(){
	gameObject = nullptr;
}
void MeshRender::Render(Shader* shader, Camera* camera){
	Matrix4 modelMatrix = gameObject->GetTransform()->GetTransformation();
	/// Get the locations of the of various uniforms
	GLuint projectionMatrixID = glGetUniformLocation(shader->getProgram(), "projectionMatrix");
	GLuint viewMatrixID = glGetUniformLocation(shader->getProgram(), "viewMatrix");
	GLuint modelMatrixID = glGetUniformLocation(shader->getProgram(), "modelMatrix");
	GLuint normalMatrixID = glGetUniformLocation(shader->getProgram(), "normalMatrix");
	GLuint lightPosID = glGetUniformLocation(shader->getProgram(), "lightPos");

	glUseProgram(shader->getProgram());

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