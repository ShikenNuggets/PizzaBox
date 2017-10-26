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
	std::vector<Rigidbody*> rbList = std::vector<Rigidbody*>();

	for(GameObject* go : currentScene->gameObjectList){
		rbList = go->GetComponentsInFamily<Rigidbody>();
		for(Rigidbody* rb : rbList){
			if (rb->GetEnable()) {
				rb->Update(deltaTime_);
			}
		}
	}
}
Vector3 PhysicEngine::SetGravity(Vector3 vec) {
	gravity = vec;
}