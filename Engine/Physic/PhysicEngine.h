#ifndef PHYSIC_ENGINE_H
#define PHYSIC_ENGINE_H

#include "../Core/SceneManager.h"

namespace Vault {
	class PhysicEngine{
	public:
		static bool Initialize();
		static void Destroy();
		
		static void Update(float deltaTime_);

		static Vector3 gravity;
		static Vector3 SetGravity(Vector3 vec);
	private:
		PhysicEngine() = delete;
		PhysicEngine(const PhysicEngine&) = delete;
		PhysicEngine(PhysicEngine&&) = delete;
		PhysicEngine& operator=(const PhysicEngine&) = delete;
		PhysicEngine& operator=(PhysicEngine&&) = delete;
		~PhysicEngine() = delete;

	};
}
#endif //!PHYSIC_ENGINE_H