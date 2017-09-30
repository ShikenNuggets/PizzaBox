#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "../Object/Component.h"
#include "PhysicEngine.h"

namespace Vault {
	class Rigidbody : public Component{
	public:
		Rigidbody(float mass_);
		~Rigidbody();

		bool Initialize();
		void Destroy();

		void Input(Transform* transform);
		void Update(Transform* transform, float deltaTime);
		void Render(Transform* transform, Shader* shader);
	private:
		Vector3 forces;
		Vector3 acceleration;
		Vector3 velocity;

		float mass;
		float angle;
	};
}
#endif //!RIGIDBODY_H