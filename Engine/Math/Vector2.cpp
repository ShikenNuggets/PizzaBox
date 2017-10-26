//Vector2.cpp
//Source code for Vector2 class
#include "Vector2.h"

#include <iostream>

using namespace Vault;

//Static and const member variables need to be defined outside of the class declaration
const float Vector2::nearZero = 1e-7f;

//Constructor
//Initialize the vector components
//Modified: 2017-07-01 || Tested: Never
Vector2::Vector2(const float x_, const float y_) : x(x_), y(y_){}

//Destructor
//This class has no pointers so this doesn't need to do anything
//Modified: 2017-07-01 || Tested: Never
Vector2::~Vector2(){}

//Add this Vector2 to another Vector2 and return the result
//Modified: 2017-07-01 || Tested: Never
Vector2 Vector2::operator +(const Vector2& v_) const{
	return Vector2(x + v_.x, y + v_.y);
}

//Subtract another Vector2 from this Vector2 and return the result
//Modified: 2017-07-01 || Tested: Never
Vector2 Vector2::operator -(const Vector2& v_) const{
	return Vector2(x - v_.x, y - v_.y);
}

//Multiply a Vector2 by a scalar and return the result
//Modified: 2017-07-01 || Tested: Never
Vector2 Vector2::operator *(const float s_) const{
	return Vector2(x * s_, y * s_);
}

//Divide a Vector2 by a scalar and return the result
//Modified: 2017-07-01 || Tested: Never
Vector2 Vector2::operator /(const float s_) const{
	if(s_ <= nearZero && s_ >= -nearZero){
		std::cout << "Warning: Attempted division by zero or near-zero! Returning original Vector2" << std::endl;
		return *this;
	}

	return Vector2(x / s_, y / s_);
}

//Add another Vector2 to this Vector2
//Modified: 2017-07-01 || Tested: Never
void Vector2::operator +=(const Vector2& v_){
	*this = *this + v_;
}

//Subtract another Vector2 from this Vector2
//Modified: 2017-07-01 || Tested: Never
void Vector2::operator -=(const Vector2& v_){
	*this = *this - v_;
}

//Multiply this Vector2 by a scalar
//Modified: 2017-07-01 || Tested: Never
void Vector2::operator *=(const float s_){
	*this = *this * s_;
}

//Divide this Vector2 by a scalar
//Modified: 2017-07-01 || Tested: Never
void Vector2::operator /=(const float s_){
	//This doesn't need to check for nearZero because the division operator already does
	//If this is changed to not use the division operator then make sure it checks for nearZero
	*this = *this / s_;
}

void Vector2::Normalize(){
	const float magnitude = sqrt((x * x) + (y * y));

	if(magnitude < nearZero && magnitude > nearZero){
		std::cout << "Error: Division by near zero attempted!" << std::endl;
		return;
	}

	x /= magnitude;
	y /= magnitude;
}

Vector2 Vector2::Normalized() const{
	const float magnitude = sqrt((x * x) + (y * y));

	if(magnitude < nearZero && magnitude > nearZero){
		std::cout << "Error: Division by near zero attempted!" << std::endl;
		return *this;
	}

	return Vector2(x / magnitude, y / magnitude);
}

Vector2 Vector2::Normalized(const Vector2& v_){
	const float magnitude = sqrt((v_.x * v_.x) + (v_.y * v_.y));

	if(magnitude < nearZero && magnitude > nearZero){
		std::cout << "Error: Division by near zero attempted!" << std::endl;
		return v_;
	}

	return Vector2(v_.x / magnitude, v_.y / magnitude);
}

std::string Vector2::ToString() {
	std::string results = std::to_string(x);
	results + ", " + std::to_string(y);
	return results;
}

Vector2::operator const float* () const{
	return static_cast<const float*>(&x);
}

Vector2::operator float* (){
	return static_cast<float*>(&x);
}