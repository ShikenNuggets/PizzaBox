#ifndef VECTOR_MATH_H
#define VECTOR_MATH_H

#include "Vector4.h"
#include "Plane.h"
#include "Sphere.h"

namespace PizzaBox{
	class VectorMath{
	public:
		static Vector3 Rotate(const Vector3& n, const float theta, const Vector3& v);

		//Reflect off a normal  
		static Vector3 Reflect(const Vector3& v, const Vector3 &p);
		//Reflect a normalized direction Vec3 off a plane 
		static Vector3 Reflect(const Vector3& v, const Plane& p);

		//Get the distance between two Vec3s 
		static float Distance(const Vector3& a, const Vector3& b);
		//Get the distance between a point (Vec3) and a plane 
		static float Distance(const Vector3& v, const Plane& p);
		//Get the distance between a sphere and a plane
		static float Distance(const Sphere& s, const Plane& p);

		VectorMath() = delete;
		VectorMath(const VectorMath&) = delete;
		VectorMath(VectorMath&&) = delete;
		VectorMath& operator=(const VectorMath&) = delete;
		VectorMath& operator=(VectorMath&&) = delete;
		~VectorMath() = delete;
	};
}

#endif //!VECTOR_MATH_H