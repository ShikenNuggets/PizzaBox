#include "MeshRender.h"
#include "../../ObjLoader.h"
using namespace Vault;

MeshRender::MeshRender(/*Material material_*/) { //: material(material_){
	LoadMesh("sphere.obj");
}
MeshRender::~MeshRender(){}

bool MeshRender::Initialize(){
	return true;
}
bool MeshRender::LoadMesh(const char* filename) {
	if (ObjLoader::LoadOBJ(filename) == false) {
		printf("Loading object failed");//just for testing
		return false;
	}
	else {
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
	shader->Bind();
	
	for (Mesh* mesh : subMesh) {
		mesh->Draw();
	}
}