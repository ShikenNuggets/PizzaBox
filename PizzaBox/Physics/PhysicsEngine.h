#ifndef PHYSIC_ENGINE_H
#define PHYSIC_ENGINE_H

#include "../Math/Vector3.h"

namespace PizzaBox{
	class PhysicsEngine{
	public:
		static bool Initialize();
		static void Destroy();
		
		static void Update(const float deltaTime_);

		static Vector3 gravity;
		static void SetGravity(const Vector3& vec);
	private:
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