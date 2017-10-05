#include "PhysicEngine.h"

#include "Rigidbody.h"

using namespace Vault;

Vector3 PhysicEngine::gravity(0.0f, -9.81f, 0.0f);

bool PhysicEngine::Initialize(){
	return true;
}

void PhysicEngine::Destroy(){
}

void PhysicEngine::Update(float deltaTime_) {
	Scene* currentScene = SceneManager::CurrentScene();
	Rigidbody* rb;

	//TODO - Get all components in children for this as well
	for(GameObject* go : currentScene->gameObjectList){
		rb = go->GetComponent<Rigidbody>();

		if(rb != nullptr){
			rb->Update(go->GetTransform(), deltaTime_);
		}
	}
}
