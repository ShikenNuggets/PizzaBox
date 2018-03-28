#ifndef QUATERNION_MATH_H
#define QUATERNION_MATH_H

#include "Quaternion.h"

namespace PizzaBox{
	class QuaternionMath{
	public:
		Quaternion Lerp(const Quaternion& q1, const Quaternion& q2, const float t);
		Quaternion Slerp(const Quaternion& q1_, const Quaternion& q2_, const float t);
	};
}

#endif //!QUATERNION_MATH_H