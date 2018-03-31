#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "../Object/Component.h"
#include "../Object/GameObject.h"

namespace PizzaBox{
	class Rigidbody : public Component{
	public:
		explicit Rigidbody(const float mass_ = 1.0f, bool useGravity_ = true);
		~Rigidbody();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Update(const float deltaTime);
		void Impulse(const Vector3& impulse);
		void AngularImpulse(const Vector3& impulse);

		//Getters
		Vector3 GetLinearVelocity();
		Vector3 GetAngularVelocity();
		Vector3 GetAcceleration();
		float GetMass();

		//Setters
		void SetLinearVelocity(const Vector3& vel);
		void SetAngularVelocity(const Vector3& vel);
		void SetAcceleration(const Vector3& accel);

		//Freeze translation of 
		//bool FreezePosAxis(const Vector3& axis, const bool isFrozen);
		//Freeze Rotation of 
		//bool FreezeRotAxis(const Vector3& axis, const bool isFrozen);
	private:
		Vector3 force, acceleration, angularAcceleration;
		Vector3 linearVelocity, angularVelocity;
		float mass;
		bool useGravity;

		void LinearMotion(const float deltaTime);
		void AngularMotion(const float deltaTime);

		//Delete unwanted constructors and assignment operators
		Rigidbody(const Rigidbody&) = delete;
		Rigidbody(Rigidbody&&) = delete;
		Rigidbody& operator=(const Rigidbody&) = delete;
		Rigidbody& operator=(Rigidbody&&) = delete;

	};
}
#endif //!RIGIDBODY_H