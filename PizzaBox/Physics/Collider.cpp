#include "Collider.h"

#include "../Script/Script.h"
#include "EPA.h"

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

void Collider::HandleCollision(Collider* collider, colInfo* col){
	//Apply physics effect to Rigidbody if this object has one
	Rigidbody* rb = gameObject->GetComponent<Rigidbody>();
	Rigidbody* rb2 = collider->gameObject->GetComponent<Rigidbody>();
	float coefficientOfRestitution = 1;
	if(rb != nullptr && rb2 != nullptr){
		EPA epa = EPA();
		epa.DoEPA(col);

	/*	Debug::Log("Normal       : " + col->collisionNormal.ToString());
		Debug::Log("ContactPoint : " + col->contactPoint.ToString());
		Debug::Log("Depth        : " + std::to_string(col->penDepth));*/
		//rb->SetLinearVelocity(gameObject->GetComponent<Rigidbody>()->GetLinearVelocity() * col->collisionNormal);
		//int x = 5;
		// Pure Reflection
		//rb->SetLinearVelocity(gameObject->GetComponent<Rigidbody>()->GetLinearVelocity() * -1);

		// Jared response to collsion
		Matrix4 it1 = GenerateInertiaTensor(this, rb->GetMass()).Inverse().ToMatrix4();
		Matrix4 it2 = GenerateInertiaTensor(collider, rb->GetMass()).Inverse().ToMatrix4();
		float r1 = (col->simplex->GetCenter1() - col->contactPoint).Magnitude();
		float r2 = (col->simplex->GetCenter2() - col->contactPoint).Magnitude();

		float p1 = -Vector3::Dot(col->collisionNormal, (rb->GetLinearVelocity(), rb2->GetLinearVelocity())) * (coefficientOfRestitution + 1);
		float p2 = rb->GetMass() + rb2->GetMass();
		float p3 = Vector3::Dot(col->collisionNormal, (it1 * ((r1 * col->collisionNormal) * r1)));
		float p4 = Vector3::Dot(col->collisionNormal, (it2 * ((r2 * col->collisionNormal) * r2)));
		float j = p1 / (p2 + p3 + p4);
		Vector3 v1f = rb->GetLinearVelocity() + (j * col->collisionNormal / rb->GetMass());
		Vector3 v2f = rb2->GetLinearVelocity() + (-j * col->collisionNormal / rb2->GetMass());
		Vector3 w1f = rb->GetAngularVelocity() + (it1 * (r1 * j * col->collisionNormal));
		Vector3 w2f = rb2->GetAngularVelocity() + (it2 * (r2 * j * col->collisionNormal));
		rb->SetLinearVelocity(-v1f);
		rb->SetAngularVelocity(w1f);
		rb2->SetLinearVelocity(-v2f);
		rb2->SetAngularVelocity(w2f);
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
	col->simplex = new Simplex(c1_->GetGameObject(), c2_->GetGameObject());;
	return col->simplex->gjkCheckCollision();
}
// Hackey, assume everything is a box
Matrix3 Collider::GenerateInertiaTensor(const Collider* const c1_, float mass) {
	Matrix3 it;
	Vector3 c1Pos = c1_->gameObject->GetTransform()->GlobalPosition() + c1_->offset;
	AABB box = AABB(c1Pos, c1_->scale);
	Vector3 size = box.upper - box.lower;
	it[0] = 0.083f * mass * ((size.x * size.x) + (size.y * size.y));
	it[4] = 0.083f * mass * ((size.z * size.z) + (size.y * size.y));
	it[8] = 0.083f * mass * ((size.z * size.z) + (size.x * size.x));
	return it;
}