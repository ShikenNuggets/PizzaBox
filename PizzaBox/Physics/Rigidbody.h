#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "Math/Math.h"
#include "Object/Component.h"
#include "Object/GameObject.h"

namespace PizzaBox{
	//Forward declaration
	struct ContactInformation;

	class Rigidbody : public Component{
	public:
		explicit Rigidbody(float mass_ = 1.0f, bool useGravity_ = true, bool freezeRotation_ = false);
		virtual ~Rigidbody() override;

		virtual bool Initialize(GameObject* go_) override;
		virtual void Destroy() override;

		void Update(float deltaTime_);
		void LinearImpulse(const Vector3& impulse_);
		void AngularImpulse(const Vector3& impulse_);

		//Getters
		inline Vector3 GetLinearVelocity() const { return linearVelocity; }
		inline Vector3 GetAngularVelocity() const { return angularVelocity; }
		inline Vector3 GetLinearAcceleration() const { return linearAcceleration; }
		inline Vector3 GetAngularAcceleration() const { return angularAcceleration; }
		inline float GetMass() const { return mass; }
		inline bool GetUseGravity() const { return useGravity; }

		//Setters
		inline void SetLinearVelocity(const Vector3& vel_){ linearVelocity = vel_; ClampLinearVelocity(); }
		inline void SetAngularVelocity(const Vector3& vel_){ angularVelocity = vel_; }
		inline void SetLinearAcceleration(const Vector3& accel_){ linearAcceleration = accel_; }
		inline void SetAngularAcceleration(const Vector3& accel_){ angularAcceleration = accel_; }
		inline void SetMass(float mass_){ mass = mass_; }
		inline void GetUseGravity(bool useGravity_){ useGravity = useGravity_; }

		inline void SetMinLinearVelocity(const Vector3& v_){ minLinearVelocity = v_; }
		inline void SetMinLinearVelocity(float f_){ minLinearVelocity = Vector3::Fill(f_); }
		inline void SetMaxLinearVelocity(const Vector3& v_){ maxLinearVelocity = v_; }
		inline void SetMaxLinearVelocity(float f_){ maxLinearVelocity = Vector3::Fill(f_); }

		inline void SetLinearVelocityLimits(const Vector3& min_, const Vector3& max_){
			SetMinLinearVelocity(min_);
			SetMaxLinearVelocity(max_);
		}

		inline void SetLinearVelocityLimits(float min_, float max_){
			SetMinLinearVelocity(min_);
			SetMaxLinearVelocity(max_);
		}

		inline void SetLinearVelocityDamping(float damping_){
			dampingValue = Math::Clamp(0.0f, 1.0f, damping_);
		}

	private:
		friend class PhysicsEngine;

		Vector3 linearAcceleration, angularAcceleration; 
		Vector3 linearVelocity, angularVelocity;
		Vector3 linearImpulse, angularImpulse;
		Vector3 minLinearVelocity, maxLinearVelocity;
		float mass, dampingValue;
		bool useGravity, freezeRotation;
		bool hasGeneratedInertiaTensor;
		Matrix4 inertiaTensor;

		void GenerateInertiaTensor();
		void ClampLinearVelocity();
		void HandleCollision(float deltaTime_, const Vector3& normal_, GameObject* body2, const Vector3& contactPoint1_, float penDepth_);
	};
}

#endif //!RIGIDBODY_H