#include "QuaternionMath.h"

using namespace PizzaBox;

Quaternion QuaternionMath::Lerp(const Quaternion& q1, const Quaternion& q2, const float t){
	return Quaternion::Normalize((q1 * (1 - t) + q2 * t));
}

Quaternion QuaternionMath::Slerp(const Quaternion& q1_, const Quaternion& q2_, const float t){
	if(t <= 0.0f){
		return q1_;
	}else if(t >= 1.0f){
		return q2_;
	}

	Quaternion q1 = Quaternion::Normalize(q1_);
	Quaternion q2 = Quaternion::Normalize(q2_);

	const float dot = Quaternion::Dot(q1, q2);
	const float theta = acos(dot);
	const float sinTheta = sin(theta);

	//Do a regular interpolation if theta is too small
	if(theta < 0.001f || sinTheta < 0.001f){
		return Lerp(q1, q2, t);
	}

	//Final Result
	Quaternion qA = q1 * sin((1.0f - t) * theta) / sinTheta;
	Quaternion qB = q2 * sin(t * theta) / sinTheta; 
	return qA + qB;
}