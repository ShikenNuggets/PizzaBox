#include "SceneManager.h"

#include <iostream>

using namespace Vault;

//Initialize all variables to default values
//A current scene index of -1 means no scene is loaded
SceneManager::SceneManager() : sceneList(std::vector<Scene*>()), currentSceneIndex(-1){
}

SceneManager::~SceneManager(){
}

bool SceneManager::Initialize(){
	return true;
}

//Not sure if we really need this, I doubt we'll be destroying this without destroying the whole engine
void SceneManager::Destroy(){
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
		//Maybe print an error message?
		std::cout << "Error: Invalid Scene Index" << std::endl;
		return;
	}

	//Unload the current scene
	sceneList[currentSceneIndex]->Destroy();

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