#include "PhysicsEngine.h"

#include <algorithm>

using namespace PizzaBox;

Vector3 PhysicsEngine::gravity(0.0f, -9.81f, 0.0f);
std::vector<Rigidbody*> PhysicsEngine::rbs;
std::vector<Collider*> PhysicsEngine::cols;
rp3d::DynamicsWorld* PhysicsEngine::world = nullptr;
float PhysicsEngine::updatesPerSecond = 120.0f;
float PhysicsEngine::timeAccumulator = 0.0f;

bool PhysicsEngine::Initialize(){
	world = new rp3d::DynamicsWorld(rp3d::Vector3(gravity.x, gravity.y, gravity.z));
	world->setIsGratityEnabled(true);
	world->enableSleeping(true);

	return true;
}

void PhysicsEngine::Destroy(){
	delete world;
	world = nullptr;
}

void PhysicsEngine::RegisterRigidbody(Rigidbody* rb_){
	_ASSERT(rb_ != nullptr);
	rbs.push_back(rb_);

	rb_->externalBody = world->createRigidBody(SetupTransform(rb_->GetGameObject()));
	rb_->externalBody->enableGravity(rb_->useGravity);
	rb_->externalBody->setIsActive(rb_->GetEnable());
	rb_->externalBody->setMass(rb_->GetMass());
	rb_->externalBody->setType(rp3d::BodyType::DYNAMIC);
}

void PhysicsEngine::RegisterCollider(Collider* col_){
	_ASSERT(col_ != nullptr);
	cols.push_back(col_);

	if(!col_->isTrigger){
		col_->externalBody = world->createRigidBody(SetupTransform(col_->GetGameObject()));
		col_->externalBody->enableGravity(false);
		col_->externalBody->setIsActive(col_->GetEnable());
		col_->externalBody->setMass(0.0f);
		col_->externalBody->setType(rp3d::BodyType::STATIC);
	}
}

void PhysicsEngine::UnregisterRigidbody(Rigidbody* rb_){
	_ASSERT(rb_ != nullptr);
	rbs.erase(std::remove(rbs.begin(), rbs.end(), rb_), rbs.end());

	world->destroyRigidBody(rb_->externalBody);
	rb_->externalBody = nullptr;
}

void PhysicsEngine::UnregisterCollider(Collider* col_){
	_ASSERT(col_ != nullptr);
	cols.erase(std::remove(cols.begin(), cols.end(), col_), cols.end());
}

void PhysicsEngine::Update(const float deltaTime_){
	//Make sure that deltaTime is positive
	_ASSERT(deltaTime_ >= 0.0f);

	for(Rigidbody* rb : rbs){
		rb->PreUpdate();
	}

	timeAccumulator += deltaTime_;
	while(timeAccumulator >= 1.0f / updatesPerSecond){
		world->update(1.0f / updatesPerSecond);
		timeAccumulator -= 1.0f / updatesPerSecond;
	}

	for(Rigidbody* rb : rbs){
		rb->Update(deltaTime_);
	}

	for(unsigned int i = 0; i < cols.size(); i++){
		for(unsigned int j = i + 1; j < cols.size(); j++){
			//If they're both triggers then we don't need to do anything here
			if(i == j || (cols[i]->isTrigger && cols[j]->isTrigger)){
				continue;
			}

			if(world->testOverlap(cols[i]->externalBody, cols[j]->externalBody) == true){
				cols[i]->HandleCollision(cols[j]);
				cols[j]->HandleCollision(cols[i]);
			}
		}
	}
}

void PhysicsEngine::SetGravity(const Vector3& vec){
	gravity = vec;
	auto rpGravity = rp3d::Vector3(gravity.x, gravity.y, gravity.z);
	world->setGravity(rpGravity);
}

rp3d::Transform PhysicsEngine::SetupTransform(const GameObject* go_){
	const Vector3& objectPos = go_->GetTransform()->GlobalPosition();
	const Quaternion& objectRot = go_->GetTransform()->GlobalRotation().ToQuaternion();

	rp3d::Vector3 pos(objectPos.x, objectPos.y, objectPos.z);
	rp3d::Quaternion rot(objectRot.x, objectRot.y, objectRot.z, objectRot.w);
	return rp3d::Transform(pos, rot);
}