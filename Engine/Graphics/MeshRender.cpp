#include "MeshRender.h"

#include "../ObjLoader.h"
#include "../Math/Matrix3.h"
#include "../Tools/Debug.h"

using namespace Vault;

MeshRender::MeshRender(std::string path_) : Component(), subMesh(std::vector<Mesh*>()), filePath(path_){
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(GameObject* go_){
	if(go_ == nullptr){
		Debug::LogError("Invalid GameObject* passed to MeshRender Component!");
		return false;
	}

	gameObject = go_;

	if(LoadMesh(filePath) == false){
		return false;
	}

	return true;
}

void MeshRender::Destroy(){
	for(Mesh* m : subMesh){
		delete m;
		m = nullptr;
	}

	subMesh.clear();
	subMesh.shrink_to_fit();

	gameObject = nullptr;
}

bool MeshRender::LoadMesh(std::string filePath_){
	if(ObjLoader::LoadOBJ(filePath_.c_str()) == false){
		Debug::LogError(filePath_ + " could not be loaded!");
		return false;
	}else{
		Debug::Log("Successfully loaded: " + filePath_);
	}

	//Get the data out of the ObjLoader and into our own mesh
	subMesh.push_back(new Mesh(ObjLoader::vertices, ObjLoader::normals, ObjLoader::uvCoords));
	return true;
}

void MeshRender::Render(Shader* shader, Camera* camera){
	#ifdef _DEBUG
	if(shader == nullptr || camera == nullptr){
		Debug::LogError("Invalid Shader* or Camera*!");
		return;
	}
	#endif //_DEBUG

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

	for(Mesh* mesh : subMesh){
		mesh->Render();
	}
}