#include "Model.h"

#include "../Resource/ObjLoader.h"
#include "../Tools/Debug.h"

using namespace Vault;

Model::Model(std::string filePath_) : Resource() {
	fileName = filePath_;
}

Model::~Model(){
}

bool Model::Load(){
	if(ObjLoader::LoadOBJ(fileName.c_str()) == false){
		Debug::LogError(fileName + " could not be loaded!");
		return false;
	}

	//Get the data out of the ObjLoader and into our own mesh
	subMesh.push_back(new Mesh(ObjLoader::vertices, ObjLoader::normals, ObjLoader::uvCoords));

	return true;
}

void Model::Unload(){
	for(unsigned int i = 0; i < subMesh.size(); i++){
		delete subMesh[i];
		subMesh[i] = nullptr;
	}

	subMesh.clear();
	subMesh.shrink_to_fit();
}