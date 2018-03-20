#include "Model.h"

#include "../Resource/ObjLoader.h"
#include "../Tools/Debug.h"

using namespace Vault;

Model::Model(const std::string filePath_) : Resource(filePath_){
}

Model::~Model(){
}

bool Model::Load(){
	//Attempt to load our meshList list with the OBJ data
	if(ObjLoader::Load(fileName, &meshList) == false){
		Debug::LogError(fileName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void Model::Unload(){
	for(Mesh* mesh : meshList){
		delete mesh;
		mesh = nullptr;
	}

	meshList.clear();
	meshList.shrink_to_fit();
}