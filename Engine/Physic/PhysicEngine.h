#ifndef PHYSIC_ENGINE_H
#define PHYSIC_ENGINE_H


#include "../Core/SceneManager.h"

namespace Vault {
	class PhysicEngine{
	public:
		PhysicEngine();
		~PhysicEngine();

		bool Initialize();
		void Destroy();
		
		void Update(float deltaTime);

		static Vector3 gravity;
	private:

	};
}
#endif //!PHYSIC_ENGINE_H