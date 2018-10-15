#include "Rigidbody.h"
#include "../Math/Euler.h"
#include "PhysicsEngine.h"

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
	PhysicsEngine::RegisterRigidbody(this);
	return true;
}

void Rigidbody::Destroy(){
	PhysicsEngine::UnregisterRigidbody(this);
	gameObject = nullptr;
}

void Rigidbody::Update(const float deltaTime){
	//Make sure deltaTime is greater than 0
	_ASSERT(deltaTime >= 0.0f);

	LinearMotion(deltaTime);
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

Vector3 Rigidbody::GetAcceleration() {
	return acceleration;
}

float Rigidbody::GetMass() {
	return mass;
}

void Rigidbody::SetLinearVelocity(const Vector3& vel) {
	linearVelocity = vel;
}

void Rigidbody::SetAngularVelocity(const Vector3& vel) {
	angularVelocity = vel;
}
void Rigidbody::SetAcceleration(const Vector3& accel) {
	acceleration = accel;
}

void Rigidbody::LinearMotion(const float deltaTime) {
	//Change linearVelocity based on Acceleration and Gravity
	if (useGravity) {

		gameObject->GetTransform()->SetPosition(
			gameObject->GetTransform()->GetPosition() + linearVelocity * deltaTime + 0.5f * (acceleration + PhysicsEngine::gravity) * deltaTime * deltaTime
		);

		linearVelocity += (acceleration + PhysicsEngine::gravity) * deltaTime;
	}
	//Change linearVelocity on Acceleration
	else {
		gameObject->GetTransform()->SetPosition(
			gameObject->GetTransform()->GetPosition() + linearVelocity * deltaTime + 0.5f * acceleration  * deltaTime * deltaTime
		);
		linearVelocity += acceleration * deltaTime;
	}
}

void Rigidbody::AngularMotion(const float deltaTime) {
	gameObject->GetTransform()->Rotate(Euler(angularVelocity) * (deltaTime / 2.0f));
}

