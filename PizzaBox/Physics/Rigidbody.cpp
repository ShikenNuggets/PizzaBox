#include "Rigidbody.h"

#include "PhysicsEngine.h"
#include "Math/Euler.h"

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

	while(!colliderAddQueue.empty()){
		BaseCollider* col = colliderAddQueue.front();
		Vector3 offset = colliderOffsetQueue.front();

		rp3d::Vector3 rpOffset(offset.x, offset.y, offset.z);

		PizzaBox::Vector3 scale = Vector3::Zero();
		float radius = 0.0f;
		float height = 0.0f;
		rp3d::ConvexMeshShape* cvShape = nullptr;
		rp3d::ConcaveShape* ccShape = nullptr;

		switch(col->shape){
			case BaseCollider::Shape::Box:
				scale = static_cast<BoxCollider*>(col)->scale;
				externalBody->addCollisionShape(new rp3d::BoxShape(rp3d::Vector3(scale.x, scale.y, scale.z)), rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				break;
			case BaseCollider::Shape::Sphere:
				radius = static_cast<SphereCollider*>(col)->radius;
				externalBody->addCollisionShape(new rp3d::SphereShape(radius), rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				break;
			case BaseCollider::Shape::Capsule:
				radius = static_cast<CapsuleCollider*>(col)->radius;
				height = static_cast<CapsuleCollider*>(col)->radius;
				externalBody->addCollisionShape(new rp3d::CapsuleShape(radius, height), rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				break;
			case BaseCollider::Shape::Convex:
				cvShape = static_cast<ConvexCollider*>(col)->shape;
				externalBody->addCollisionShape(cvShape, rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				break;
			case BaseCollider::Shape::Concave:
				ccShape = static_cast<ConcaveCollider*>(col)->shape;
				externalBody->addCollisionShape(ccShape, rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
			default:
				break;
		}

		colliderAddQueue.pop();
		colliderOffsetQueue.pop();
	}

	externalBody->setIsActive(GetEnable());
}

void Rigidbody::Update(const float deltaTime_){
	//Make sure deltaTime is greater than 0
	_ASSERT(deltaTime_ >= 0.0f);

	const auto& newLV = externalBody->getLinearVelocity();
	const auto& newAV = externalBody->getAngularVelocity();

	linearVelocity = Vector3(newLV.x, newLV.y, newLV.z);
	angularVelocity = Vector3(newAV.x, newAV.y, newAV.z);

	ApplyTransform(externalBody->getTransform());

	//LinearMotion(deltaTime_);
	//AngularMotion(deltaTime_);
}

void Rigidbody::Impulse(const Vector3& impulse_){
	linearImpulse += impulse_;
}

void Rigidbody::AngularImpulse(const Vector3& impulse_){
	angularImpulse += impulse_;
}

void Rigidbody::AddCollider(BaseCollider* collider_, const Vector3& offset_){
	colliderAddQueue.push(collider_);
	colliderOffsetQueue.push(offset_);
}

Vector3 Rigidbody::GetLinearVelocity(){
	return linearVelocity;
}

Vector3 Rigidbody::GetAngularVelocity(){
	return angularVelocity;
}

Vector3 Rigidbody::GetAcceleration(){
	return acceleration;
}

float Rigidbody::GetMass(){
	return mass;
}

void Rigidbody::SetLinearVelocity(const Vector3& vel_){
	linearVelocity = vel_;
}

void Rigidbody::SetAngularVelocity(const Vector3& vel_){
	angularVelocity = vel_;
}
void Rigidbody::SetAcceleration(const Vector3& accel_){
	acceleration = accel_;
}

void Rigidbody::ApplyTransform(const rp3d::Transform& transform_){
	const auto& newPos = transform_.getPosition();
	const auto& newRot = transform_.getOrientation();

	gameObject->SetPosition(newPos.x, newPos.y, newPos.z);
	gameObject->SetRotation(Quaternion(newRot.w, newRot.x, newRot.y, newRot.z).ToEuler());
}

void Rigidbody::LinearMotion(const float deltaTime){
	if(useGravity){
		gameObject->GetTransform()->Translate(linearVelocity * deltaTime + 0.5f * (acceleration + PhysicsEngine::Gravity()) * deltaTime * deltaTime);
		linearVelocity += (acceleration + PhysicsEngine::Gravity()) * deltaTime;
	}else{
		gameObject->GetTransform()->Translate(linearVelocity * deltaTime + 0.5f * acceleration  * deltaTime * deltaTime);
		linearVelocity += acceleration * deltaTime;
	}
}

void Rigidbody::AngularMotion(const float deltaTime){
	gameObject->GetTransform()->Rotate(Euler(angularVelocity) * (deltaTime / 2.0f));
}