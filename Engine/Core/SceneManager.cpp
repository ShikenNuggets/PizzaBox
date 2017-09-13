#include "SceneManager.h"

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
	if(sceneIndex_ > sceneList.size()){
		//If the scene index is invalid, don't do anything
		//Maybe print an error message?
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