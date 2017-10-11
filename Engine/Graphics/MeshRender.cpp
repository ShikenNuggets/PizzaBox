#include "MeshRender.h"
#include "../ObjLoader.h"
#include "RenderEngine.h"
#include "../Math/Matrix3.h"

using namespace Vault;

//TODO - viewMatrix(Matrix4::Identity())
MeshRender::MeshRender(std::string path_) : Component(), subMesh(std::vector<Mesh*>()), filePath(path_){
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(GameObject* go_){
	gameObject = go_;

	if(LoadMesh(filePath.c_str()) == false){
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

bool MeshRender::LoadMesh(const char* filename){
	if(ObjLoader::LoadOBJ(filename) == false){
		printf("Loading object failed\n");
		return false;
	}else{
		printf("Loading object was successful\n");
	}

	/// Get the data out of the ObjLoader and into our own mesh
	subMesh.push_back(new Mesh(ObjLoader::vertices, ObjLoader::normals, ObjLoader::uvCoords));
	return true;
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

	Vector3 lightPos = Vector3(0.0f, 15.0f, -50.0f);
	glUniform3fv(lightPosID, 1, lightPos);

	for (Mesh* mesh : subMesh) {
		mesh->Render();
	}
}