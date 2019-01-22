#ifndef COLLIDER_TYPES_H
#define COLLIDER_TYPES_H

#include "../Math/Vector.h"

namespace PizzaBox{
	struct BaseCollider{
		enum class Shape{
			Box,
			Sphere,
			Capsule,
			Convex,
			Concave
		};

		BaseCollider(Shape shape_) : shape(shape_){}

		Shape shape;
	};

	struct BoxCollider : public BaseCollider{
		BoxCollider(const Vector3& scale_) : BaseCollider(Shape::Box), scale(scale_){}

		Vector3 scale;
	};

	struct SphereCollider : public BaseCollider{
		SphereCollider(float radius_) : BaseCollider(Shape::Sphere), radius(radius_){}

		float radius;
	};
}

#endif //!COLLIDER_TYPES_H