#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "../Object/Component.h"
#include "PhysicEngine.h"

namespace Vault {
	class Rigidbody : public Component{
	public:
		Rigidbody(float mass_);
		~Rigidbody();

		bool Initialize(GameObject* go_);
		void Destroy();

		void Update(float deltaTime);
	private:
		Vector3 forces;
		Vector3 acceleration;
		Vector3 velocity;

		float mass;
		float angle;
	};
}
#endif //!RIGIDBODY_H