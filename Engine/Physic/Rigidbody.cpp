#include "Rigidbody.h"

using namespace Vault;

Rigidbody::Rigidbody(float mass_) : Component(), mass(mass_){}

Rigidbody::~Rigidbody(){}

bool Rigidbody::Initialize(GameObject* go_){
	gameObject = go_;
	return true;
}

void Rigidbody::Destroy(){
	gameObject = nullptr;
}

void Rigidbody::Update(float deltaTime){
	force = PhysicEngine::gravity * mass;

	if(gameObject->GetTransform()->GetPosition().y < -8.0f){
		velocity = Vector3(0.0f, 0.3f, 0.0f);	
	}

	if(gameObject->GetTransform()->GetPosition().y > 10.0f){
		velocity = Vector3(0.0f, -0.3f, 0.0f);
	}

	acceleration = force / mass;
	velocity += acceleration * (deltaTime * deltaTime);
	gameObject->GetTransform()->SetPosition(gameObject->GetTransform()->GetPosition() + velocity);
}
Vector3 Rigidbody::GetVelocity() {
	return velocity;
}