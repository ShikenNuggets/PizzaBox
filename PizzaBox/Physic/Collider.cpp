#include "Collider.h"
#include "Rigidbody.h"

using namespace PizzaBox;

Collider::Collider(const Vector3& scale_, const Vector3& offset_) : Component(), scale(scale_), offset(offset_){
}

Collider::~Collider(){
}

bool Collider::Initialize(GameObject* go_){
	_ASSERT(go_ != nullptr);
	gameObject = go_;

	return true;
}

void Collider::Destroy(){
}

void Collider::HandleCollision(const Collider* const collider){
	Debug::Log("Collision!");
	if (gameObject->GetComponent<Rigidbody>() != nullptr) {
		gameObject->GetComponent<Rigidbody>()->SetLinearVelocity(gameObject->GetComponent<Rigidbody>()->GetLinearVelocity() * -1);
	}
	else if (collider->gameObject->GetComponent<Rigidbody>() != nullptr) {
		collider->gameObject->GetComponent<Rigidbody>()->SetLinearVelocity(collider->gameObject->GetComponent<Rigidbody>()->GetLinearVelocity() * -1);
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