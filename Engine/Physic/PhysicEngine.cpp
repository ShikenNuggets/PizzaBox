#include "PhysicEngine.h"

using namespace Vault;

Vector3 PhysicEngine::gravity(0.0f,-9.8f,0.0f);

PhysicEngine::PhysicEngine()
{
}

bool PhysicEngine::Initialize() {
	return true;
}
void PhysicEngine::Update(float deltaTime) {

	Scene* currentScene = SceneManager::CurrentScene();

	for (unsigned int i = 0; i < currentScene->gameObjectList.size(); i++) {
		currentScene->gameObjectList[i]->Update(deltaTime);
	}
}
void PhysicEngine::Destroy() {

}
PhysicEngine::~PhysicEngine()
{
}
