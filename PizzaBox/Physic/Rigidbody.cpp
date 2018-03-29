#include "Rigidbody.h"
#include "../Math/Euler.h"
#include "PhysicEngine.h"

using namespace PizzaBox;

Rigidbody::Rigidbody(const float mass_, bool useGravity_) : Component(), mass(mass_), useGravity(useGravity_){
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

	//force = PhysicEngine::gravity * mass;

	//if(gameObject->GetTransform()->GetPosition().y <= -8.0f){
	//	linearVelocity = Vector3(0.0f, 18.0f, 0.0f);
	//}

	//if(gameObject->GetTransform()->GetPosition().y >= 10.0f){
	//	//velocity = Vector3(0.0f, -3.0f, 0.0f);
	//}

	//acceleration = force / mass;
	//
	//Vector3 translation = linearVelocity * deltaTime + ((acceleration * deltaTime * deltaTime) / 2);
	//linearVelocity += acceleration * deltaTime;
	//gameObject->GetTransform()->SetPosition(gameObject->GetTransform()->GetPosition() + translation);

	//LinearMotion(deltaTime);
	AngularMotion(deltaTime);
}

void Rigidbody::Impulse(const Vector3& impulse){
	linearVelocity += impulse;
}

void Rigidbody::AngularImpulse(const Vector3& impulse) {
	angularVelocity += impulse;
}

Vector3 Rigidbody::GetLinearVelocity(){
	return linearVelocity;
}

Vector3 Rigidbody::GetAngularVelocity() {
	return angularVelocity;
}

void Rigidbody::SetLinearVelocity(const Vector3& vel) {
	linearVelocity = vel;
}

void Rigidbody::SetAngularVelocity(const Vector3& vel) {
	angularVelocity = vel;
}

void Rigidbody::LinearMotion(const float deltaTime) {
	if (useGravity) {
		gameObject->GetTransform()->SetPosition(gameObject->GetTransform()->GetPosition() + linearVelocity * deltaTime + 0.5f * (acceleration + PhysicEngine::gravity) * deltaTime * deltaTime);
		linearVelocity += (acceleration + PhysicEngine::gravity) * deltaTime;
	}
	else {
		gameObject->GetTransform()->SetPosition(gameObject->GetTransform()->GetPosition() + linearVelocity * deltaTime + 0.5f * acceleration  * deltaTime * deltaTime);
		linearVelocity += acceleration * deltaTime;
	}
}

void Rigidbody::AngularMotion(const float deltaTime) {
	gameObject->GetTransform()->Rotate(Euler(angularVelocity) * (deltaTime / 2.0f));
}

