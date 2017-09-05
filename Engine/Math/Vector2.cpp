//Vector2.cpp
//Source code for Vector2 class
//Contributors: Carter Rennick
#include "Vector2.h"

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