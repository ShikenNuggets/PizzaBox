#include "Model.h"
#include "../Resource/ObjLoader.h"
using namespace Vault;

Model::Model(std::string filePath) : Resource() {
	fileName = filePath;
}
Model::~Model() {

}
void Model::Load() {
	if (ObjLoader::LoadOBJ(fileName.c_str()) == false) {
		printf("Loading object failed\n");
	}
	/// Get the data out of the ObjLoader and into our own mesh
	subMesh.push_back(new Mesh(ObjLoader::vertices, ObjLoader::normals, ObjLoader::uvCoords));
}
void Model::Unload() {

}