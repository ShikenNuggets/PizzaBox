#include "MeshRender.h"
#include "../ObjLoader.h"
#include "RenderEngine.h"
#include "../Math/Matrix3.h"

using namespace Vault;

//TODO - viewMatrix(Matrix4::Identity())
MeshRender::MeshRender(std::string path_) : subMesh(std::vector<Mesh*>()), filePath(path_), viewMatrix(){
}

MeshRender::~MeshRender(){}

bool MeshRender::Initialize(){
	if(LoadMesh(filePath.c_str()) == false){
		return false;
	}

	viewMatrix = (viewMatrix[0] = 1.0f,   viewMatrix[4] = 0.0f,   viewMatrix[8] = 0.0f,   viewMatrix[12] = 0.0f,
				  viewMatrix[1] = 0.0f,   viewMatrix[5] = 1.0f,   viewMatrix[9] = 0.0f,   viewMatrix[13] = 0.0f,
				  viewMatrix[2] = 0.0f,   viewMatrix[6] = 0.0f,   viewMatrix[10] = 1.0f,   viewMatrix[14] = 0.0f,
				  viewMatrix[3] = 0.0f,   viewMatrix[7] = 0.0f,   viewMatrix[11] = 0.0f,   viewMatrix[15] = 1.0f);
	return true;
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

void MeshRender::Destroy(){
	for(Mesh* m : subMesh){
		delete m;
		m = nullptr;
	}

	subMesh.clear();
	subMesh.shrink_to_fit();
}

void MeshRender::Input(Transform* transform){}

void MeshRender::Update(Transform* transform,float deltaTime_){}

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
	Matrix3 normalMatrix = modelMatrix;
	glUniformMatrix3fv(normalMatrixID, 1, GL_FALSE, normalMatrix);
	glUniformMatrix4fv(modelMatrixID, 1, GL_FALSE, viewMatrix * modelMatrix);
	//Vector3 lightPos = Vector3(5.0f, 0.0f, 5.0f);
	//glUniformMatrix3fv(lightPosID, 1, GL_FALSE, lightPos);
	for (Mesh* mesh : subMesh) {
		mesh->Render();
	}
}