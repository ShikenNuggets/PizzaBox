#ifndef COLLIDER_H
#define COLLIDER_H

#include <reactphysics3d.h>
#include <collision/CollisionCallback.h>
#include <collision/ContactManifold.h>
#include <constraint/ContactPoint.h>

#include "Math/Math.h"
#include "Physics/ColliderTypes.h"
#include "Object/Component.h"
#include "Object/GameObject.h"

namespace PizzaBox{
	struct PhysicsMaterial{
		PhysicsMaterial(float f_, float b_) : friction(f_), bounciness(b_){
			SetFriction(f_);
			SetBounciness(b_);
		}

		float friction;
		float bounciness;

		void SetFriction(float f_){
			friction = Math::Clamp(0.0f, 1.0f, f_);
		}

		void SetBounciness(float b_){
			//ReactPhysics forces us to restrict bounciness
			bounciness = Math::Clamp(0.0f, 1.0f, b_);
		}
	};

	struct ContactInformation{
		ContactInformation(){}

		rp3d::Vector3 normal;
		rp3d::Body *body1, *body2;
		rp3d::ContactPoint* contactPoint;
	};

	struct CollisionCallback : public rp3d::CollisionCallback{
		CollisionCallback(){}

		std::vector<ContactInformation> collisions;

		virtual void notifyContact(const rp3d::CollisionCallback::CollisionCallbackInfo& collisionInfo_) override{
			ContactInformation info;
			info.normal = -collisionInfo_.contactManifoldElements->getContactManifold()->getContactPoints()->getNormal();
			info.body1 = collisionInfo_.body1;
			info.body2 = collisionInfo_.body2;
			info.contactPoint = collisionInfo_.contactManifoldElements->getContactManifold()->getContactPoints();
			collisions.push_back(info);
		}
	};

	class Collider : public Component{
	public:
		Collider(BaseCollider* shape_, const Vector3& offset_ = Vector3::Zero(), bool isTrigger_ = false);
		~Collider();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;
		
		void PreUpdate();
		static bool CheckCollision(const Collider* const c1_, const Collider* const c2_);

		inline void SetPhysicsMaterial(PhysicsMaterial material_){ material = material_; }
		inline PhysicsMaterial GetPhysicsMaterial(){ return material; }
		void RecalculateBounds();
		Vector3 GetMinBounds() { return minBounds; }
		Vector3 GetMaxBounds() { return maxBounds; }
	private:
		friend class PhysicsEngine;

		PhysicsMaterial material;
		Vector3 offset;
		bool isTrigger;
		rp3d::CollisionBody* externalBody;
		BaseCollider* shape;
		Vector3 minBounds, maxBounds;

		void ColliderType(BaseCollider* shape_);
	};
}

#endif //!COLLIDER_H