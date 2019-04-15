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

Rigidbody::Rigidbody(float mass_, bool useGravity_, bool freezeRotation_) : Component(), mass(mass_), useGravity(useGravity_), freezeRotation(freezeRotation_), dampingValue(0.0f), hasGeneratedInertiaTensor(false){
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

void Rigidbody::HandleCollision(float deltaTime_, const Vector3& normal_, GameObject* body2, const Vector3& contactPoint1_, const Vector3& contactPoint2_, float penDepth_){
	//Get collider of current body
	Collider* col = gameObject->GetComponent<Collider>();
	if (col == nullptr) {
		Debug::Log("No Collider Found on GameObject with Rigidbody. ");
		return;
	}

	//Get collider of second body
	Collider* col2 = gameObject->GetComponent<Collider>();
	if (col2 == nullptr) {
		Debug::Log("No Collider Found on GameObject with Rigidbody. ");
		return;
	}
	//If Inertia had not been generated
	if(!hasGeneratedInertiaTensor){
		GenerateInertiaTensor();
		hasGeneratedInertiaTensor = true;
	}

	//Default value for second body
	float b2Mass = 1.0f;
	Vector3 b2Velocity = Vector3::Zero();
	Vector3 b2AngularVelocity = Vector3::Zero();
	Matrix4 b2InertiaTensor = Matrix4::Identity();

	//If second body has a rigid body fill out values
	Rigidbody* rb = body2->GetComponent<Rigidbody>();
	if(rb != nullptr){
		b2Mass = rb->GetMass();
		b2Velocity = rb->GetLinearVelocity();
		b2AngularVelocity = rb->GetAngularVelocity();
		//If Inertia had not been generated
		if(!rb->hasGeneratedInertiaTensor){
			rb->GenerateInertiaTensor();
			rb->hasGeneratedInertiaTensor = true;
		}

		b2InertiaTensor = rb->inertiaTensor;
	}

	// Move Objects outside of each other
	//if (body2->IsStatic()) {
	//	gameObject->Translate(normal_ * penDepth_);
	//}
	//else {
	//	// Only 0.25f since it happens twice
	//	gameObject->Translate(normal_ * (0.25f * penDepth_));
	//	body2->Translate(-normal_ * (0.25f * penDepth_));
	//}

	//Calculate Coulomb friction model between two objects
	float friction = Math::Sqrt(Math::Pow(col->GetPhysicsMaterial().friction, 2) + Math::Pow(col2->GetPhysicsMaterial().friction, 2));		// Temp

	float vr = Vector3::Dot(normal_, (linearVelocity - b2Velocity));

	//TODO - Currently we just use the object's position as its center of mass, we'll probably want to be able to change this
	Vector3 r1 = (gameObject->GetTransform()->GetTransformation() * contactPoint1_) - gameObject->GlobalPosition(); 
	Vector3 r2 = (gameObject->GetTransform()->GetTransformation() * contactPoint2_) - body2->GlobalPosition();

	//Current body segment
	Vector3 js1 = Vector3::Cross(r1, normal_);
	js1 = inertiaTensor.Inverse() * js1;
	js1 = Vector3::Cross(js1, r1);
	float jSeg1 = Vector3::Dot(normal_, js1);

	//Second body segment
	auto js2 = Vector3::Cross(r2, normal_);
	js2 = b2InertiaTensor.Inverse() * js2;
	js2 = Vector3::Cross(js2, r2);
	float jSeg2 = Vector3::Dot(normal_, js2);

	//Calculate Response Impuse Magnitude
	float j = -(1.0f + col->GetPhysicsMaterial().bounciness) * vr;
	j /= ((1.0f / mass) + (1.0f / b2Mass) + jSeg1 + jSeg2);

	auto test = (j * normal_) / mass;
	auto vf1 = linearVelocity + (j * normal_) / mass;
	auto wf1 = angularVelocity + inertiaTensor * Vector3::Cross(r1, j * normal_);

	//Set Current bodys linear and angular velocity
	SetLinearVelocity(-vf1);
	SetAngularVelocity(-wf1);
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