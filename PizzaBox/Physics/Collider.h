#ifndef COLLIDER_H
#define COLLIDER_H

#include <reactphysics3d.h>

#include "../Object/Component.h"
#include "../Object/GameObject.h"
#include "AABB.h"

namespace PizzaBox{
	class Collider : public Component{
	public:
		Collider(const Vector3& scale_, const Vector3& offset_ = Vector3(0.0f, 0.0f, 0.0f));
		~Collider();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void HandleCollision(const Collider* const collider);

		static bool CheckCollision(const Collider* const c1_, const Collider* const c2_);

	private:
		friend class PhysicsEngine;

		Vector3 scale;
		Vector3 offset;
		rp3d::RigidBody* externalBody;
	};
}

#endif //!COLLIDER_H