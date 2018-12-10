#ifndef COLLIDER_H
#define COLLIDER_H

#include "../Object/Component.h"
#include "../Object/GameObject.h"
#include "AABB.h"
#include "Simplex.h"

struct colInfo {
	Simplex* simplex;
	Vector3 collisionNormal;
	Vector3 contactPoint;
};

namespace PizzaBox{
	class Collider : public Component{
	public:
		Collider(const Vector3& scale_, const Vector3& offset_ = Vector3(0.0f, 0.0f, 0.0f));
		~Collider();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void HandleCollision(const Collider* const collider);

		static bool CheckCollision(const Collider* const c1_, const Collider* const c2_);
		static bool GJKCheckCollision(const Collider* const c1_, const Collider* const c2_, colInfo* col);
		static void RunEPA(colInfo* col);
	private:
		Vector3 scale;
		Vector3 offset;
	};
}

#endif //!COLLIDER_H