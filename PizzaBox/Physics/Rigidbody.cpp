#include "Rigidbody.h"
#include "../Math/Euler.h"
#include "PhysicsEngine.h"

using namespace PizzaBox;

Rigidbody::Rigidbody(const float mass_, bool useGravity_) : Component(), mass(mass_), useGravity(useGravity_), externalBody(nullptr){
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

void Rigidbody::PreUpdate(){
	externalBody->setTransform(PhysicsEngine::SetupTransform(gameObject));

	const Vector3& f = linearImpulse;
	externalBody->applyForceToCenterOfMass(rp3d::Vector3(f.x, f.y, f.z));
	linearImpulse = Vector3();

	const Vector3& a = angularImpulse;
	externalBody->applyTorque(rp3d::Vector3(a.x, a.y, a.z));
	angularImpulse = Vector3();

	externalBody->setIsActive(GetEnable());
}

void Rigidbody::Update(const float deltaTime){
	//Make sure deltaTime is greater than 0
	_ASSERT(deltaTime >= 0.0f);

	const auto& newLV = externalBody->getLinearVelocity();
	const auto& newAV = externalBody->getAngularVelocity();

	linearVelocity = Vector3(newLV.x, newLV.y, newLV.z);
	angularVelocity = Vector3(newAV.x, newAV.y, newAV.z);

	ApplyTransform(externalBody->getTransform());

	//LinearMotion(deltaTime);
	//AngularMotion(deltaTime);
}

void Rigidbody::Impulse(const Vector3& impulse){
	linearImpulse += impulse;
}

void Rigidbody::AngularImpulse(const Vector3& impulse) {
	angularImpulse += impulse;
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

void Rigidbody::ApplyTransform(const rp3d::Transform& transform_){
	const auto& newPos = transform_.getPosition();
	const auto& newRot = transform_.getOrientation();

	gameObject->SetPosition(newPos.x, newPos.y, newPos.z);
	gameObject->SetRotation(Quaternion(newRot.w, newRot.x, newRot.y, newRot.z).ToEuler());
}

void Rigidbody::LinearMotion(const float deltaTime) {
	if (useGravity) {

		gameObject->GetTransform()->SetPosition(
			gameObject->GetTransform()->GetPosition() + linearVelocity * deltaTime + 0.5f * (acceleration + PhysicsEngine::gravity) * deltaTime * deltaTime
		);

		linearVelocity += (acceleration + PhysicsEngine::gravity) * deltaTime;
	}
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

