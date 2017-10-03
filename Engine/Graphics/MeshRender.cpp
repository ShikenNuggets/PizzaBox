#include "MeshRender.h"

#include "../ObjLoader.h"
#include "RenderEngine.h"
#include "../Math/Matrix3.h"

using namespace Vault;

MeshRender::MeshRender(/*Material material_*/) { //: material(material_){
	LoadMesh("Resources/Models/cube.obj");
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(){
	return true;
}
bool MeshRender::LoadMesh(const char* filename){
	if(ObjLoader::LoadOBJ(filename) == false){
		printf("Loading object failed");//just for testing
		return false;
	}else{
		printf("Loading object was successful");//just for testing
	}
	
	/// Get the data out of the ObjLoader and into our own mesh
	subMesh.push_back(new Mesh(ObjLoader::vertices, ObjLoader::normals, ObjLoader::uvCoords));
	return true;
}

void MeshRender::Destroy(){}

void MeshRender::Input(Transform* transform){}

void MeshRender::Update(Transform* transform){}

void MeshRender::Render(Transform* transform, Shader* shader){
	Matrix4 modelMatrix = transform->GetTransformation();

	shader->getProgram();
	/// Get the locations of the of various uniforms
	GLint projectionMatrixID = glGetUniformLocation(shader->getProgram(), "projectionMatrix");
	GLint viewMatrixID = glGetUniformLocation(shader->getProgram(), "viewMatrix");
	GLint modelMatrixID = glGetUniformLocation(shader->getProgram(), "modelMatrix");
	GLint normalMatrixID = glGetUniformLocation(shader->getProgram(), "normalMatrix");
	GLint lightPosID = glGetUniformLocation(shader->getProgram(), "lightPos");

	glUseProgram(shader->getProgram());

	glUniformMatrix4fv(projectionMatrixID, 1, GL_FALSE, RenderEngine::GetMainCamera()->GetProjectionMatrix());
	glUniformMatrix4fv(viewMatrixID, 1, GL_FALSE, RenderEngine::GetMainCamera()->GetViewMatrix());
	glUniformMatrix4fv(modelMatrixID, 1, GL_FALSE, modelMatrix);

	/// Assigning the 4x4 modelMatrix to the 3x3 normalMatrix 
	/// copies just the upper 3x3 of the modelMatrix
	Matrix3 normalMatrix = modelMatrix;
	glUniformMatrix3fv(normalMatrixID, 1, GL_FALSE, normalMatrix);

	Vector3 lightPos = Vector3(0.0f, 0.0f, 0.0f);
	glUniformMatrix3fv(lightPosID, 1, GL_FALSE, lightPos);

	for (Mesh* mesh : subMesh) {
		mesh->Render();
	}
}