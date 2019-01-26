#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include <reactphysics3d.h>

#include "ColliderTypes.h"
#include "Object/Component.h"
#include "Object/GameObject.h"

namespace PizzaBox{
	class Rigidbody : public Component{
	public:
		explicit Rigidbody(const float mass_ = 1.0f, bool useGravity_ = true, bool freezeRotation_ = false);
		virtual ~Rigidbody() override;

		virtual bool Initialize(GameObject* go_) override;
		virtual void Destroy() override;

		void PreUpdate();
		void Update(const float deltaTime_);
		void Impulse(const Vector3& impulse_);
		void AngularImpulse(const Vector3& impulse_);

		void AddCollider(BaseCollider* collider_, const Vector3& offset_ = Vector3::Zero());

		//Getters
		Vector3 GetLinearVelocity();
		Vector3 GetAngularVelocity();
		Vector3 GetAcceleration();
		float GetMass();

		//Setters
		void SetLinearVelocity(const Vector3& vel_);
		void SetAngularVelocity(const Vector3& vel_);
		void SetAcceleration(const Vector3& accel_);

		//Freeze translation of 
		//bool FreezePosAxis(const Vector3& axis, const bool isFrozen);
		//Freeze Rotation of 
		//bool FreezeRotAxis(const Vector3& axis, const bool isFrozen);
	private:
		friend class PhysicsEngine;

		Vector3 force, acceleration, angularAcceleration;
		Vector3 linearVelocity, angularVelocity;
		float mass;
		bool useGravity;
		bool freezeRotation;
		rp3d::RigidBody* externalBody;
		std::vector<rp3d::CollisionShape*> colliders;

		std::queue<BaseCollider*> colliderAddQueue;
		std::queue<Vector3> colliderOffsetQueue;

		Vector3 linearImpulse;
		Vector3 angularImpulse;

		void ApplyTransform(const rp3d::Transform& transform_);
		void LinearMotion(const float deltaTime_);
		void AngularMotion(const float deltaTime_);

		void HandleCollision(const GameObject* const collider_);
	};
}

#endif //!RIGIDBODY_H