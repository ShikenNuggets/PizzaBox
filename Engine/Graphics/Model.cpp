#include "Model.h"

#include "../Resource/ObjLoader.h"
#include "../Tools/Debug.h"

using namespace Vault;

Model::Model(const std::string filePath_) : Resource(filePath_){
}

Model::~Model(){
}

bool Model::Load(){
	ObjLoader loader = ObjLoader();

	if(loader.LoadOBJ(fileName) == false){
		Debug::LogError(fileName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	//Get the data out of the ObjLoader and into our own mesh
	subMesh.push_back(new Mesh(loader.vertices, loader.normals, loader.uvCoords));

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