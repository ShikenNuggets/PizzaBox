#include "PhysicsEngine.h"

#include <algorithm>

#include "Rigidbody.h"
#include "Collider.h"
#include "../Core/SceneManager.h"

using namespace PizzaBox;

Vector3 PhysicsEngine::gravity(0.0f, -9.81f, 0.0f);

bool PhysicsEngine::Initialize(){
	return true;
}

void PhysicsEngine::Destroy(){
}

void PhysicsEngine::Update(const float deltaTime_){
	//Make sure that deltaTime is positive
	_ASSERT(deltaTime_ >= 0.0f);

	std::vector<Rigidbody*> rbList = SceneManager::CurrentScene()->GetComponentsInScene<Rigidbody>();
	std::vector<Collider*> colList = SceneManager::CurrentScene()->GetComponentsInScene<Collider>();
	//Remove any Rigidbodies and Colliders that are disabled
	rbList.erase(std::remove_if(rbList.begin(), rbList.end(), [](const Rigidbody* rb){ return !rb->GetEnable(); }), rbList.end());
	colList.erase(std::remove_if(colList.begin(), colList.end(), [](const Collider* col){ return !col->GetEnable(); }), colList.end());

	for(Rigidbody* rb : rbList){
		rb->Update(deltaTime_);
	}
	//Run through all objects with collision and check them against each other
	//TODO: Spacial Partitioning will change some of this
	for(unsigned int i = 0; i < colList.size(); i++){
		for(unsigned int j = i + 1; j < colList.size(); j++){
			//Static objects don't need to check collision against each other
			if(colList[i]->GetGameObject()->IsStatic() || colList[j]->GetGameObject()->IsStatic()){
				continue;
			}

			if(Collider::GJKCheckCollision(colList[i], colList[j])){
				colList[i]->HandleCollision(colList[j]);
				colList[j]->HandleCollision(colList[i]);
			}
		}
	}
}

void PhysicsEngine::SetGravity(const Vector3& vec){
	gravity = vec;
}