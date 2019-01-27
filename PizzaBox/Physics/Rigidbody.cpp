#include "Rigidbody.h"

#include "PhysicsEngine.h"
#include "Math/Euler.h"
#include "Script/Script.h"

using namespace PizzaBox;

Rigidbody::Rigidbody(const float mass_, bool useGravity_, bool freezeRotation_) : Component(), mass(mass_), useGravity(useGravity_), externalBody(nullptr), freezeRotation(freezeRotation_){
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

		rp3d::CollisionShape* shape = nullptr;
		PizzaBox::Vector3 scale = Vector3::Zero();
		float radius = 0.0f;
		float height = 0.0f;

		switch(col->shape){
			case BaseCollider::Shape::Box:
				scale = static_cast<BoxCollider*>(col)->scale;
				shape = new rp3d::BoxShape(rp3d::Vector3(scale.x, scale.y, scale.z));
				externalBody->addCollisionShape(shape, rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				colliders.push_back(shape);
				break;
			case BaseCollider::Shape::Sphere:
				radius = static_cast<SphereCollider*>(col)->radius;
<<<<<<< HEAD
				shape = new rp3d::SphereShape(radius);
				externalBody->addCollisionShape(shape, rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				colliders.push_back(shape);
				break;
			case BaseCollider::Shape::Capsule:
				radius = static_cast<CapsuleCollider*>(col)->radius;
				height = static_cast<CapsuleCollider*>(col)->height;
				shape = new rp3d::CapsuleShape(radius, height);
				externalBody->addCollisionShape(shape, rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				colliders.push_back(shape);
				break;
			case BaseCollider::Shape::Convex:
				shape = static_cast<ConvexCollider*>(col)->shape;
				externalBody->addCollisionShape(shape, rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				colliders.push_back(shape);
				break;
			case BaseCollider::Shape::Concave:
				shape = static_cast<ConcaveCollider*>(col)->shape;
				externalBody->addCollisionShape(shape, rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), mass);
				colliders.push_back(shape);
=======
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
>>>>>>> 9cb5f1ef84ebc4c7cb717a4a1f813d987e1ade3d
			default:
				break;
		}

		colliderAddQueue.pop();
		colliderOffsetQueue.pop();
	}

	externalBody->setIsActive(GetEnable());

	Vector3 pos = gameObject->GlobalPosition();
	Quaternion rot = gameObject->GetRotation().ToQuaternion();

	rp3d::Vector3 newPos(pos.x, pos.y, pos.z);
	rp3d::Quaternion newRot(rot.x, rot.y, rot.z, rot.w);
	externalBody->setTransform(rp3d::Transform(newPos, newRot));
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

	if(!freezeRotation){
		gameObject->SetRotation(Quaternion(newRot.w, newRot.x, newRot.y, newRot.z).ToEuler());
	}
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

void Rigidbody::HandleCollision(const GameObject* const collider_){
	//Apply physics effect to Rigidbody if this object has one
	//Rigidbody* rb = gameObject->GetComponent<Rigidbody>();
	//if(rb != nullptr){
	//	rb->SetLinearVelocity(gameObject->GetComponent<Rigidbody>()->GetLinearVelocity() * -1);
	//}

	//Tell any scripts this object has about the collision
	std::vector<Script*> scripts = gameObject->GetComponents<Script>();
	for(Script* s : scripts){
		s->OnCollision(collider_);
	}
}