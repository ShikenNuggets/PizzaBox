#ifndef PHYSIC_ENGINE_H
#define PHYSIC_ENGINE_H

#include "../Math/Vector3.h"

namespace Vault{
	class PhysicEngine{
	public:
		static bool Initialize();
		static void Destroy();
		
		static void Update(const float deltaTime_);

		static Vector3 gravity;
		static void SetGravity(const Vector3& vec);
	private:
		//Delete unwanted compiler-generated constructors, destructors and assignment operators
		PhysicEngine() = delete;
		PhysicEngine(const PhysicEngine&) = delete;
		PhysicEngine(PhysicEngine&&) = delete;
		PhysicEngine& operator=(const PhysicEngine&) = delete;
		PhysicEngine& operator=(PhysicEngine&&) = delete;
		~PhysicEngine() = delete;
	};
}
#endif //!PHYSIC_ENGINE_H