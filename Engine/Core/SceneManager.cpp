#include "SceneManager.h"

#include <iostream>

using namespace Vault;

std::vector<Scene*> SceneManager::sceneList = std::vector<Scene*>();
int SceneManager::currentSceneIndex = -1;

bool SceneManager::Initialize(){
	return true;
}

void SceneManager::Destroy(){
	for(Scene* scene : sceneList){
		if(scene != nullptr){
			scene->Destroy();
			delete scene;
			scene = nullptr;
		}
	}
	sceneList.clear();
	sceneList.shrink_to_fit();
}

void SceneManager::AddScene(Scene* newScene_){
	sceneList.push_back(newScene_);
}

void SceneManager::LoadScene(int sceneIndex_){
	unsigned int unsignedIndex_ = 0;
	if(sceneIndex_ >= 0){
		unsignedIndex_ = sceneIndex_;
	}

	//Use the unsigned index here to prevent a bug
	//If the index was signed and negative, this statement would evaluate as true,
	//which is unintuitive and not what we want
	if(unsignedIndex_ > sceneList.size()){
		//If the scene index is invalid, don't do anything
		std::cout << "Error: Invalid Scene Index" << std::endl;
		return;
	}

	//Unload the current scene
	if(currentSceneIndex != -1){
		sceneList[currentSceneIndex]->Destroy();
	}

	if(sceneIndex_ < 0){
		//No need to load a new scene
		currentSceneIndex = -1;
	}else{
		currentSceneIndex = sceneIndex_;
		sceneList[currentSceneIndex]->Initialize();
	}
}

Scene* SceneManager::CurrentScene(){
	if(currentSceneIndex < 0){
		return nullptr;
	}else{
		return sceneList[currentSceneIndex];
	}
}