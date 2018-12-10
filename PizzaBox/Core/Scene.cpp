#include "Scene.h"

#include "GameManager.h"

using namespace PizzaBox;

Scene::Scene() : gameObjectList(std::vector<GameObject*>()), sky(nullptr), createQueue(std::queue<GameObject*>()), destroyQueue(std::queue<GameObject*>()), skyQueue(std::queue<Sky*>()){
}

Scene::~Scene(){
	//This shouldn't be necessary but in Debug mode we'll do it anyway just to be safe and avoid memory leaks
#ifdef _DEBUG
	bool displayWarning = false;
	for(GameObject* go : gameObjectList){
		if(go != nullptr){
			//If there are undestroyed gameobjects in memory here then we're not unloading objects properly
			//Unload the objects and then alert the user
			displayWarning = true;
			go->Destroy();
			delete go;
			go = nullptr;
		}
	}

	if(displayWarning){
		Debug::LogWarning("You might have a memory leak in your scene! Do you cleanup your GameObjects in the Destroy function?", __FILE__, __LINE__);
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();
#endif //_DEBUG

	while(!createQueue.empty()){
		delete createQueue.front();
		createQueue.pop();
	}

	while(!destroyQueue.empty()){
		//Objects in the destroyQueue will have already been deleted
		//Attempting to delete them again here would cause memory corruption
		destroyQueue.pop();
	}

	
}

void Scene::Destroy() {
	if (sky != nullptr) {
		sky->Destroy();
		delete sky;
		sky = nullptr;
	}
}

bool Scene::Update(){
	//Create any objects that are set to be created
	while(!createQueue.empty()){
		_ASSERT(createQueue.front() != nullptr);
		GameObject* go = createQueue.front();
		createQueue.pop();

		if(go->Initialize() == false){
			Debug::LogError("Could not create GameObject!", __FILE__, __LINE__);
			GameManager::Stop();
			return false;
		}

		gameObjectList.push_back(go);
	}

	//Destroy any objects that are set to be destroyed
	while(!destroyQueue.empty()){
		_ASSERT(destroyQueue.front() != nullptr);
		GameObject* go = destroyQueue.front();
		destroyQueue.pop();

		go->Destroy();
		delete go;
		gameObjectList.erase(std::remove(gameObjectList.begin(), gameObjectList.end(), go), gameObjectList.end());
	}

	while(!skyQueue.empty()){
		//Delete the current sky
		if(sky != nullptr){
			sky->Destroy();
			delete sky;
			sky = nullptr;
		}

		sky = skyQueue.front();
		skyQueue.pop();
		if(sky->Initialize() == false){
			return false;
		}
	}

	for(GameObject* go : gameObjectList){
		if(go->Update() == false){
			return false;
		}
	}

	return true;
}

void Scene::DestroyObject(GameObject* go_){
	//Must be a valid GameObject pointer
	_ASSERT(go_ != nullptr);
	destroyQueue.push(go_);
}

Sky* Scene::GetSky(){
	return sky;
}

void Scene::SetSky(Sky* sky_){
	_ASSERT(sky_ != nullptr);
	skyQueue.push(sky_);
}