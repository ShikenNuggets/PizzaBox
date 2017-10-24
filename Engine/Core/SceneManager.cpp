#include "SceneManager.h"

#include <iostream>

#include "../Core/GameManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

std::vector<Scene*> SceneManager::sceneList = std::vector<Scene*>();
int SceneManager::currentSceneIndex = -1;

bool SceneManager::Initialize(){
	//These probably aren't necessary but it's best to play it safe
	sceneList.clear();
	sceneList.shrink_to_fit();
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
	if(newScene_ != nullptr){
		sceneList.push_back(newScene_);	
	}else{
		Debug::LogWarning("Attempted to add a nullptr to the scene list!");
	}
}

bool SceneManager::LoadScene(int sceneIndex_){
	unsigned int unsignedIndex_ = 0;
	if(sceneIndex_ >= 0){
		unsignedIndex_ = sceneIndex_;
	}

	//Use the unsigned index here to prevent a bug
	//If the index was signed and negative, this statement would evaluate as true,
	//which is unintuitive and not what we want
	if(unsignedIndex_ > sceneList.size()){
		//If the scene index is invalid, don't do anything
		Debug::LogError("Invalid Scene Index!");
		return false;
	}

	//Unload the current scene
	if(currentSceneIndex != -1){
		sceneList[currentSceneIndex]->Destroy();
	}

	if(sceneIndex_ < 0){
		//Don't load a new scene if a negative number was entered
		currentSceneIndex = -1;
	}else{
		currentSceneIndex = sceneIndex_;
		if(sceneList[currentSceneIndex]->Initialize() == false){
			Debug::LogError("Scene could not be initialized!");
			GameManager::Stop();
			return false;
		}
	}

	return true;
}

Scene* SceneManager::CurrentScene(){
	if(currentSceneIndex < 0){
		return nullptr; //No scene is currently loaded
	}else{
		return sceneList[currentSceneIndex];
	}
}