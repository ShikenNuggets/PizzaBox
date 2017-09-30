#include "Rigidbody.h"

using namespace Vault;

Rigidbody::Rigidbody(float mass_) :mass(mass_){
	if (mass == 0) {
		mass = 1;
	}
}
bool Rigidbody::Initialize(){
	return true;
}


void Rigidbody::Input(Transform* transform){}
void Rigidbody::Update(Transform* transform, float deltaTime){
	forces = Vector3(0.0f, 0.0f, 0.0f);
	forces = PhysicEngine::gravity * mass;
	//add force here from keypress
	
	acceleration = forces / mass;
	velocity += acceleration*(deltaTime * deltaTime);
	transform->SetPosition(transform->GetPosition() + velocity);
}
void Rigidbody::Render(Transform* transform, Shader* shader){}

void Rigidbody::Destroy(){}

Rigidbody::~Rigidbody()
{
}