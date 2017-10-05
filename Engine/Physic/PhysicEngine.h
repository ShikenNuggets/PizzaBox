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
	};
}
#endif //!PHYSIC_ENGINE_H