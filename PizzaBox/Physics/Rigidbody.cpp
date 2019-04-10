#include "Rigidbody.h"

#include <rttr/registration.h>

#include "PhysicsEngine.h"
#include "Math/Euler.h"
#include "Script/Script.h"
#include "Tools/Debug.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<Rigidbody>("Rigidbody")
		.constructor()
		.constructor<float, bool, bool>()
		.method("Initialize", &Rigidbody::Initialize)
		.method("Destroy", &Rigidbody::Destroy)
		.method("Update", &Rigidbody::Update)
		.method("LinearImpulse", &Rigidbody::LinearImpulse)
		.method("AngularImpulse", &Rigidbody::AngularImpulse)
		.method("GetLinearVelocity", &Rigidbody::GetLinearVelocity)
		.method("GetAngularVelocity", &Rigidbody::GetAngularVelocity)
		.method("GetLinearAcceleration", &Rigidbody::GetLinearAcceleration)
		.method("GetAngularAcceleration", &Rigidbody::GetAngularAcceleration)
		.method("GetMass", &Rigidbody::GetMass)
		.method("SetLinearVelocity", &Rigidbody::SetLinearVelocity)
		.method("SetAngularVelocity", &Rigidbody::SetAngularVelocity)
		.method("SetLinearAcceleration", &Rigidbody::SetLinearAcceleration)
		.method("SetAngularAcceleration", &Rigidbody::SetAngularAcceleration)
		.method("SetMass", &Rigidbody::SetMass)
		.method("SetMinLinearVelocity", static_cast<void(Rigidbody::*)(const Vector3&)>(&Rigidbody::SetMinLinearVelocity))
		.method("SetMinLinearVelocity", static_cast<void(Rigidbody::*)(float)>(&Rigidbody::SetMinLinearVelocity))
		.method("SetMaxLinearVelocity", static_cast<void(Rigidbody::*)(const Vector3&)>(&Rigidbody::SetMaxLinearVelocity))
		.method("SetMaxLinearVelocity", static_cast<void(Rigidbody::*)(float)>(&Rigidbody::SetMaxLinearVelocity))
		.method("SetLinearVelocityLimits", static_cast<void(Rigidbody::*)(const Vector3&, const Vector3&)>(&Rigidbody::SetLinearVelocityLimits))
		.method("SetLinearVelocityLimits", static_cast<void(Rigidbody::*)(float, float)>(&Rigidbody::SetLinearVelocityLimits))
		.method("SetLinearVelocityDamping", &Rigidbody::SetLinearVelocityDamping);
}
#pragma warning( pop )

Rigidbody::Rigidbody(float mass_, bool useGravity_, bool freezeRotation_) : Component(), mass(mass_), useGravity(useGravity_), freezeRotation(freezeRotation_), dampingValue(0.0f){
	//Make sure that mass is positive
	_ASSERT(mass >= 0.0f);

	minLinearVelocity = Vector3::Fill(-Math::Infinity());
	maxLinearVelocity = Vector3::Fill(Math::Infinity());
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

void Rigidbody::Update(float deltaTime_){
	//Make sure deltaTime is greater than 0
	_ASSERT(deltaTime_ >= 0.0f);
	 
	linearAcceleration = linearImpulse / mass;
	//angularAcceleration = angularImpulse / mass;

	ClampLinearVelocity();
	
	// Linear Motion
	if (useGravity) {
		gameObject->GetTransform()->Translate(linearVelocity * deltaTime_ + 0.5f * (linearAcceleration + PhysicsEngine::Gravity()) * deltaTime_ * deltaTime_);
		linearVelocity += (linearAcceleration + PhysicsEngine::Gravity()) * deltaTime_;
	}
	else {
		gameObject->GetTransform()->Translate(linearVelocity * deltaTime_ + 0.5f * linearAcceleration  * deltaTime_ * deltaTime_);
		linearVelocity += linearAcceleration * deltaTime_;
	}
	// Angular Motion
	gameObject->GetTransform()->Rotate(Euler(angularVelocity) * (deltaTime_ / 2.0f));
	//angularVelocity += angularAcceleration * deltaTime_;

	linearAcceleration = Vector3::Zero();
	linearImpulse = Vector3::Zero();
}

void Rigidbody::LinearImpulse(const Vector3& impulse_){
	linearImpulse += impulse_;
}

void Rigidbody::AngularImpulse(const Vector3& impulse_){
	angularImpulse += impulse_;
}

void Rigidbody::ClampLinearVelocity(){
	linearVelocity.x = Math::Clamp(minLinearVelocity.x, maxLinearVelocity.x, linearVelocity.x);
	linearVelocity.y = Math::Clamp(minLinearVelocity.y, maxLinearVelocity.y, linearVelocity.y);
	linearVelocity.z = Math::Clamp(minLinearVelocity.z, maxLinearVelocity.z, linearVelocity.z); 
}

void Rigidbody::HandleCollision(float deltaTime_, const Vector3& normal_, GameObject* body2){
	Rigidbody* rb = body2->GetComponent<Rigidbody>();
	Vector3 b2Velocity = Vector3::Zero();
	Collider* col = gameObject->GetComponent<Collider>();
	if (col == nullptr) {
		Debug::Log("No Collider Found on GameObject with Rigidbody. ");
		return;
	}

	Collider* col2 = gameObject->GetComponent<Collider>();
	if (col2 == nullptr) {
		Debug::Log("No Collider Found on GameObject with Rigidbody. ");
		return;
	}

	float b2Mass = 1.0f;
	if(rb != nullptr){
		b2Mass = rb->GetMass();
		b2Velocity = rb->GetLinearVelocity();
	}

	//Calculate friction between two objects
	float friction = Math::Sqrt(Math::Pow(col->GetPhysicsMaterial().friction, 2) + Math::Pow(col2->GetPhysicsMaterial().friction, 2));		// Temp
	//float j = -(1 + col->GetPhysicsMaterial().bounciness) * (Vector3::Dot((b2Velocity - linearVelocity), normal_) * deltaTime_) / ((1 / mass) + (1 / b2Mass));
	float vr = Vector3::Dot(normal_, (linearVelocity - rb->linearVelocity));
	//doing segment one stuff
	Vector3 r1 = gameObject->GetPosition()
	float jSeg1 = Vector3::Dot(normal_, (inertiaTensor.Inverse() * Vector3::Cross(gameObject->GetPosition(), normal_) * gameObject->GetPosition()));
	float j = -vr * (1 + col->GetPhysicsMaterial().bounciness) / ((1 / mass) + (1 / b2Mass) + jSeg1 + );
}

void Rigidbody::GenerateInertiaTensor() {
	inertiaTensor = Matrix4();
	float factor = (1.0f / 3.0f) * mass;
	Collider* c = gameObject->GetComponent<Collider>();
	if (c == nullptr)
		return;
	c->RecalculateBounds();
	Vector3 boundExtent = 0.5f * (c->GetMaxBounds() - c->GetMinBounds());
	if (boundExtent.x <= 0 || boundExtent.y <= 0 || boundExtent.z <= 0) {
		return;
	}
	float xSq, ySq, zSq;
	xSq = boundExtent.x * boundExtent.x;
	ySq = boundExtent.y * boundExtent.y;
	zSq = boundExtent.z * boundExtent.z;

	inertiaTensor = Matrix4(factor * (ySq + zSq), 0.0f, 0.0f, 0.0f, 
		0.0f, factor * (xSq + zSq), 0.0f, 0.0f,
		0.0f, 0.0f, factor * (xSq + ySq), 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
}