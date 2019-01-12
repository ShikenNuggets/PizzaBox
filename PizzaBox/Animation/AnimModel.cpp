#include "AnimModel.h"

#include "../Graphics/ModelLoader.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

AnimModel::AnimModel(const std::string& filePath_) : Resource(filePath_){
}

AnimModel::~AnimModel(){
}

bool AnimModel::Load(){
	meshList = ModelLoader::LoadAnimModel(fileName);
	if(meshList.empty()){
		Debug::LogError(fileName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	meshList.shrink_to_fit();

	return true;
}

void AnimModel::Unload(){
	for(AnimMesh* mesh : meshList){
		delete mesh;
		mesh = nullptr;
	}

	meshList.clear();
	meshList.shrink_to_fit();
}