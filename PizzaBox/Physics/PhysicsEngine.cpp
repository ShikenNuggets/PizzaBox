#include "PhysicsEngine.h"

#include <algorithm>

#include "Rigidbody.h"
#include "Collider.h"
#include "../Core/SceneManager.h"

using namespace PizzaBox;

Vector3 PhysicsEngine::gravity(0.0f, -9.81f, 0.0f);
std::vector<Rigidbody*> PhysicsEngine::rbs;
std::vector<Collider*> PhysicsEngine::cols;

bool PhysicsEngine::Initialize(){
	return true;
}

void PhysicsEngine::Destroy(){
}

void PhysicsEngine::RegisterRigidbody(Rigidbody* rb_){
	_ASSERT(rb_ != nullptr);
	rbs.push_back(rb_);
}

void PhysicsEngine::RegisterCollider(Collider* col_){
	_ASSERT(col_ != nullptr);
	cols.push_back(col_);
}

void PhysicsEngine::UnregisterRigidbody(Rigidbody* rb_){
	_ASSERT(rb_ != nullptr);
	rbs.erase(std::remove(rbs.begin(), rbs.end(), rb_), rbs.end());
}

void PhysicsEngine::UnregisterCollider(Collider* col_){
	_ASSERT(col_ != nullptr);
	cols.erase(std::remove(cols.begin(), cols.end(), col_), cols.end());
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

	for(unsigned int i = 0; i < colList.size(); i++){
		for(unsigned int j = i + 1; j < colList.size(); j++){
			if(Collider::CheckCollision(colList[i], colList[j])){
				colList[i]->HandleCollision(colList[j]);
				colList[j]->HandleCollision(colList[i]);
			}
		}
	}
}

void PhysicsEngine::SetGravity(const Vector3& vec){
	gravity = vec;
}