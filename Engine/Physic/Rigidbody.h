#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "../Object/Component.h"
#include "../Object/GameObject.h"

namespace Vault{
	class Rigidbody : public Component{
	public:
		explicit Rigidbody(float mass_ = 1.0f);
		~Rigidbody();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Update(float deltaTime);
		void Impulse(Vector3 impulse);
		Vector3 GetVelocity();
		//Freeze translation of 
		bool FreezePosAxis(Vector3 axis, bool isFrozen);
		//Freeze Rotation of 
		bool FreezeRotAxis(Vector3 axis, bool isFrozen);
	private:
		Vector3 force;
		Vector3 acceleration;
		Vector3 velocity;
		float mass;

		//Delete unwanted constructors and assignment operators
		Rigidbody(const Rigidbody&) = delete;
		Rigidbody(Rigidbody&&) = delete;
		Rigidbody& operator=(const Rigidbody&) = delete;
		Rigidbody& operator=(Rigidbody&&) = delete;

	};
}
#endif //!RIGIDBODY_H