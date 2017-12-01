#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "../Object/Component.h"
#include "../Object/GameObject.h"

namespace Vault{
	class Rigidbody : public Component{
	public:
		explicit Rigidbody(float mass_ = 1.0f);
		~Rigidbody();

		bool Initialize(GameObject* go_);
		void Destroy();

		void Update(float deltaTime);
		Vector3 GetVelocity();
		//Freeze translation of 
		bool FreezePosX(bool isFrozen);
		bool FreezePosY(bool isFrozen);
		bool FreezePosZ(bool isFrozen);
		//Freeze Rotation of 
		bool FreezeRotX(bool isFrozen);
		bool FreezeRotY(bool isFrozen);
		bool FreezeRotZ(bool isFrozen);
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