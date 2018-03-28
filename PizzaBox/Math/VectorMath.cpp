#include "VectorMath.h"

using namespace PizzaBox;

Vector3 VectorMath::Rotate(const Vector3& n, const float theta, const Vector3& v){
	return v * cos(theta) + Vector3::Dot(v, n) * n * (1.0f - cos(theta)) + Vector3::Cross(n, v) * sin(theta);
}

Vector3 VectorMath::Reflect(const Vector3& v, const Vector3& n){
	return ((2.0f * Vector3::Dot(v, n)) * n - v);
}

Vector3 VectorMath::Reflect(const Vector3& v, const Plane& n){
	return ((2.0f * Vector3::Dot(v, n.point)) * n.point - v);
}

float VectorMath::Distance(const Vector3& a, const Vector3& b){
	return Vector3::Magnitude(a - b);
}

float VectorMath::Distance(const Vector3& v, const Plane& p){
	return Vector3::Dot(v, p.point) - p.d;
}

float VectorMath::Distance(const Sphere& s, const Plane& p){
	return Distance(s.point, p.point) - s.radius;
}