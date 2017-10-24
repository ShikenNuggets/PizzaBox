#include "Rigidbody.h"

#include "PhysicEngine.h"

using namespace Vault;

Rigidbody::Rigidbody(float mass_) : Component(), mass(mass_){
}

Rigidbody::~Rigidbody(){}

bool Rigidbody::Initialize(GameObject* go_){
	if(go_ == nullptr){
		Debug::LogError("Invalid GameObject* passed to Rigidbody Component!");
		return false;
	}

	gameObject = go_;
	return true;
}

void Rigidbody::Destroy(){
	gameObject = nullptr;
}

void Rigidbody::Update(float deltaTime){
	force = PhysicEngine::gravity * mass;

	if(gameObject->GetTransform()->GetPosition().y <= -8.0f){
		velocity = Vector3(0.0f, 18.0f, 0.0f);	
	}

	if(gameObject->GetTransform()->GetPosition().y >= 10.0f){
		//velocity = Vector3(0.0f, -3.0f, 0.0f);
	}

	acceleration = force / mass;

	Vector3 translation = velocity * deltaTime + ((acceleration * deltaTime * deltaTime) / 2);
	velocity += acceleration * (deltaTime);
	gameObject->GetTransform()->SetPosition(gameObject->GetTransform()->GetPosition() + translation);
}