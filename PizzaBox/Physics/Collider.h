#ifndef COLLIDER_H
#define COLLIDER_H

#include "../Object/Component.h"
#include "../Object/GameObject.h"
#include "AABB.h"
#include "Simplex.h"
#include "Rigidbody.h"


namespace PizzaBox{
	struct colInfo{
		colInfo() : simplex(nullptr), collisionNormal(), contactPoint(), penDepth(0.0f){
		}

		~colInfo(){
			if(simplex != nullptr){
				delete simplex;
				simplex = nullptr;
			}
		}

		Simplex* simplex;
		Vector3 collisionNormal;
		Vector3 contactPoint;
		float penDepth;
	};

	class Collider : public Component{
	public:
		Collider(const Vector3& scale_, const Vector3& offset_ = Vector3(0.0f, 0.0f, 0.0f));
		~Collider();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void HandleCollision(Collider* collider, colInfo* col);

		static bool CheckCollision(const Collider* const c1_, const Collider* const c2_);
		static bool GJKCheckCollision(const Collider* const c1_, const Collider* const c2_, colInfo* col);
		static Matrix3 GenerateInertiaTensor(const Collider* const c1_, float mass);
	private:
		Vector3 scale;
		Vector3 offset;
	};
}

#endif //!COLLIDER_H