#include "Rigidbody.h"

#include "PhysicEngine.h"

using namespace Vault;

Rigidbody::Rigidbody(const float mass_) : Component(), mass(mass_){
	//Make sure that mass is positive
	//TODO - If we decide that a mass of 0 is not allowed, change this to:
	//ASSERT(mass > 0.0f);
	_ASSERT(mass >= 0.0f);
}

Rigidbody::~Rigidbody(){
}

bool Rigidbody::Initialize(GameObject* go_){
	_ASSERT(go_ != nullptr);

	gameObject = go_;
	return true;
}

void Rigidbody::Destroy(){
	gameObject = nullptr;
}

void Rigidbody::Update(const float deltaTime){
	//Make sure deltaTime is greater than 0
	_ASSERT(deltaTime >= 0.0f);

	force = PhysicEngine::gravity * mass;

	if(gameObject->GetTransform()->GetPosition().y <= -8.0f){
		velocity = Vector3(0.0f, 18.0f, 0.0f);	
	}

	if(gameObject->GetTransform()->GetPosition().y >= 10.0f){
		//velocity = Vector3(0.0f, -3.0f, 0.0f);
	}

	acceleration = force / mass;
	
	Vector3 translation = velocity * deltaTime + ((acceleration * deltaTime * deltaTime) / 2);
	velocity += acceleration * deltaTime;
	gameObject->GetTransform()->SetPosition(gameObject->GetTransform()->GetPosition() + translation);
}

void Rigidbody::Impulse(const Vector3& impulse){
	velocity += impulse;
}

Vector3 Rigidbody::GetVelocity(){
	return velocity;
}