#ifndef AABB_H
#define AABB_H

#include "../Math/Vector3.h"

namespace PizzaBox{
	struct AABB{
		AABB(const Vector3& pos_, const Vector3& scale_) : lower(Vector3()), upper(Vector3()){
			lower.x = pos_.x - scale_.x;
			lower.y = pos_.y - scale_.y;
			lower.z = pos_.z - scale_.z;

			upper.x = pos_.x + scale_.x;
			upper.y = pos_.y + scale_.y;
			upper.z = pos_.z + scale_.z;
		}

		Vector3 lower;
		Vector3 upper;
	};
}

#endif //!AABB_H