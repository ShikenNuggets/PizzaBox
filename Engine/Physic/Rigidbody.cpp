#include "Rigidbody.h"

using namespace Vault;

Rigidbody::Rigidbody(float mass_) : Component(), mass(mass_){
	if(mass == 0.0f){
		mass = 1.0f;
	}

	angle = 45.0f;
}

Rigidbody::~Rigidbody(){}

bool Rigidbody::Initialize(GameObject* go_){
	gameObject = go_;
	return true;
}

void Rigidbody::Destroy(){
	gameObject = nullptr;
}

void Rigidbody::Update(float deltaTime){
	forces = Vector3(0.0f, 0.0f, 0.0f);
	forces = PhysicEngine::gravity * mass;

	if(gameObject->GetTransform()->GetPosition().y < -8.0f){
		velocity = Vector3(0.0f, 0.3f, 0.0f);	
	}

	if(gameObject->GetTransform()->GetPosition().y > 10.0f){
		velocity = Vector3(0.0f, -0.3f, 0.0f);
	}

	acceleration = forces / mass;
	velocity += acceleration * (deltaTime * deltaTime);
	gameObject->GetTransform()->SetPosition(gameObject->GetTransform()->GetPosition() + velocity);
	//gameObject->GetTransform()->SetRotation(angle, Vault::Vector3(0.0f, 1.0f, 0.0f));
	angle += 10;
}