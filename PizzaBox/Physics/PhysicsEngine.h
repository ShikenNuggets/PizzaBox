#ifndef PHYSIC_ENGINE_H
#define PHYSIC_ENGINE_H

#include <reactphysics3d.h>

#include "Collider.h"
#include "Rigidbody.h"

namespace PizzaBox{
	class PhysicsEngine{
	public:
		static bool Initialize();
		static void Destroy();

		static void RegisterRigidbody(Rigidbody* rb_);
		static void RegisterCollider(Collider* col_);

		static void UnregisterRigidbody(Rigidbody* rb_);
		static void UnregisterCollider(Collider* col_);
		
		static void Update(const float deltaTime_);

		
		static Vector3 Gravity(){ return gravity; }
		static void SetGravity(const Vector3& vec);
		static rp3d::Transform SetupTransform(const GameObject* go_);

	private:
		static Vector3 gravity;
		static std::vector<Rigidbody*> rbs;
		static std::vector<Collider*> cols;
		static rp3d::DynamicsWorld* world;
		static float updatesPerSecond;
		static float timeAccumulator;

		//Delete unwanted compiler-generated constructors, destructors and assignment operators
		PhysicsEngine() = delete;
		PhysicsEngine(const PhysicsEngine&) = delete;
		PhysicsEngine(PhysicsEngine&&) = delete;
		PhysicsEngine& operator=(const PhysicsEngine&) = delete;
		PhysicsEngine& operator=(PhysicsEngine&&) = delete;
		~PhysicsEngine() = delete;
	};
}
#endif //!PHYSIC_ENGINE_H