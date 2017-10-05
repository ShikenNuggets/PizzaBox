#include "Rigidbody.h"

using namespace Vault;

Rigidbody::Rigidbody(float mass_) :mass(mass_){
	if(mass == 0){
		mass = 1;
	}

	angle = 45.0f;
}

bool Rigidbody::Initialize(){
	return true;
}

void Rigidbody::Input(Transform* transform){}

void Rigidbody::Update(Transform* transform, float deltaTime){
	forces = Vector3(0.0f, 0.0f, 0.0f);
	forces = PhysicEngine::gravity * mass;
	//add force here from keypress
	if (transform->GetPosition().y < -8.0f) {
		velocity = Vector3(0.0f, 0.3f, 0.0f);
		
	}
	if (transform->GetPosition().y > 10.0f) {
		velocity = Vector3(0.0f, -0.3f, 0.0f);
	}
	acceleration = forces / mass;
	velocity += acceleration * (deltaTime * deltaTime);
	transform->SetPosition(transform->GetPosition() + velocity);
	transform->SetRotation(angle, Vault::Vector3(0.0f, 1.0f, 0.0f));
	angle += 10;
}

void Rigidbody::Render(Transform* transform, Shader* shader){}

void Rigidbody::Destroy(){}

Rigidbody::~Rigidbody()
{
}