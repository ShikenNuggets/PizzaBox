#include "Collider.h"

#include "Rigidbody.h"
#include "../Script/Script.h"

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
	//Apply physics effect to Rigidbody if this object has one
	Rigidbody* rb = gameObject->GetComponent<Rigidbody>();
	if(rb != nullptr){
		rb->SetLinearVelocity(gameObject->GetComponent<Rigidbody>()->GetLinearVelocity() * -1);

	}

	//Tell any scripts this object has about the collision
	std::vector<Script*> scripts = gameObject->GetComponents<Script>();
	for(Script* s : scripts){
		s->OnCollision(collider->gameObject);
	}
}

bool Collider::CheckCollision(const Collider* const c1_, const Collider* const c2_){
	//Get positions of both colliders
	Vector3 c1Pos = c1_->gameObject->GetTransform()->GlobalPosition() + c1_->offset;
	Vector3 c2Pos = c2_->gameObject->GetTransform()->GlobalPosition() + c2_->offset;
	//Create 'boxes' for each collider
	AABB c1Box = AABB(c1Pos, c1_->scale);
	AABB c2Box = AABB(c2Pos, c2_->scale);
	//Test boxes against each other to confirm the event of a collision
	if(c1Box.upper.x > c2Box.lower.x && c1Box.lower.x < c2Box.upper.x){
		if(c1Box.upper.y > c2Box.lower.y && c1Box.lower.y < c2Box.upper.y){
			if(c1Box.upper.z > c2Box.lower.z && c1Box.lower.z < c2Box.upper.z){
				return true;
			}
		}
	}
	//Nothing has happened
	return false;
}

// TODO: Convert to return simplex IF s.gjkCheckCollision is true. Use simplex for EPA
bool Collider::GJKCheckCollision(const Collider * const c1_, const Collider * const c2_, colInfo* col){
	col->simplex = &Simplex(c1_->GetGameObject(), c2_->GetGameObject());;
	return col->simplex->gjkCheckCollision();
}

void Collider::RunEPA(colInfo* col) {
	
}