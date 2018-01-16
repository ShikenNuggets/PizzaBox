#include "PhysicEngine.h"

#include "Rigidbody.h"
#include "../Core/SceneManager.h"

using namespace Vault;

Vector3 PhysicEngine::gravity(0.0f, -9.81f, 0.0f);

bool PhysicEngine::Initialize(){
	return true;
}

void PhysicEngine::Destroy(){
}

void PhysicEngine::Update(const float deltaTime_){
	//Make sure that deltaTime is positive
	_ASSERT(deltaTime_ >= 0.0f);

	std::vector<Rigidbody*> rbList = SceneManager::CurrentScene()->GetComponentsInScene<Rigidbody>();

	for(Rigidbody* rb : rbList){
		if(rb->GetEnable()){
			rb->Update(deltaTime_);
		}
	}
}

void PhysicEngine::SetGravity(const Vector3& vec){
	gravity = vec;
}