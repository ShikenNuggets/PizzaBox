#include "Collider.h"

#include "AABB.h"
#include "Rigidbody.h"
#include "PhysicsEngine.h"
#include "Script/Script.h"

using namespace PizzaBox;

Collider::Collider(const Vector3& scale_, const Vector3& offset_, bool isTrigger_) : Component(), scale(scale_), isTrigger(isTrigger_), offset(offset_), externalBody(nullptr){
}

Collider::~Collider(){
}

bool Collider::Initialize(GameObject* go_){
	_ASSERT(go_ != nullptr);

	gameObject = go_;
	PhysicsEngine::RegisterCollider(this);

	if(externalBody != nullptr){
		rp3d::Vector3 rpOffset(offset.x, offset.y, offset.z);
		externalBody->addCollisionShape(new rp3d::BoxShape(rp3d::Vector3(scale.x, scale.y, scale.z)), rp3d::Transform(rpOffset, rp3d::Quaternion::identity()), 0.0f);
	}

	return true;
}

void Collider::Destroy(){
	PhysicsEngine::UnregisterCollider(this);
}

void Collider::PreUpdate(){
	if(externalBody == nullptr){
		return;
	}

	Vector3 pos = gameObject->GlobalPosition();
	Quaternion rot = gameObject->GetRotation().ToQuaternion();

	rp3d::Vector3 newPos(pos.x, pos.y, pos.z);
	rp3d::Quaternion newRot(rot.x, rot.y, rot.z, rot.w);
	externalBody->setTransform(rp3d::Transform(newPos, newRot));
}

void Collider::HandleCollision(const GameObject* const collider_){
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

bool Collider::CheckCollision(const Collider* const c1_, const Collider* const c2_){
	Vector3 c1Pos = c1_->gameObject->GetTransform()->GlobalPosition() + c1_->offset;
	Vector3 c2Pos = c2_->gameObject->GetTransform()->GlobalPosition() + c2_->offset;

	AABB c1Box = AABB(c1Pos, c1_->scale);
	AABB c2Box = AABB(c2Pos, c2_->scale);

	if(c1Box.upper.x > c2Box.lower.x && c1Box.lower.x < c2Box.upper.x){
		if(c1Box.upper.y > c2Box.lower.y && c1Box.lower.y < c2Box.upper.y){
			if(c1Box.upper.z > c2Box.lower.z && c1Box.lower.z < c2Box.upper.z){
				return true;
			}
		}
	}

	return false;
}