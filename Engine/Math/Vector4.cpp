//Vector4.cpp
//Source code for Vector4
//Contributors: Carter Rennick
#include "Vector4.h"

//We're in the Vault namespace
using namespace Vault;

//Static and const member variables need to be defined outside the class
const float Vector4::nearZero = 1e-7f;

//Constructor
//Initialize all Vector components
//Modified: 2017-07-03 || Tested: Never
Vector4::Vector4(const float x_, const float y_, const float z_, const float w_) : x(x_), y(y_), z(z_), w(w_){}

//Destructor
//This class has no pointers so this doesn't need to do anything
//Modified: 2017-07-03 || Tested: Never
Vector4::~Vector4(){}

//Add a Vector2 to this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator +(const Vector2& v_) const{
	return Vector4(x + v_.x, y + v_.y, z, w);
}

//Add a Vector3 to this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator +(const Vector3& v_) const{
	return Vector4(x + v_.x, y + v_.y, z + v_.z, w);
}

//Add another Vector4 to this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator +(const Vector4& v_) const{
	return Vector4(x + v_.x, y + v_.y, z + v_.z, w + v_.w);
}

//Subtract a Vector2 from this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator -(const Vector2& v_) const{
	return Vector4(x - v_.x, y - v_.y, z, w);
}

//Subtract a Vector3 from this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator -(const Vector3& v_) const{
	return Vector4(x - v_.x, y - v_.y, z - v_.z, w);
}

//Subtract another Vector4 from this and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator -(const Vector4& v_) const{
	return Vector4(x - v_.x, y - v_.y, z - v_.z, w - v_.w);
}

//Multiply this by a scalar and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator *(const float s_) const{
	return Vector4(x * s_, y * s_, z * s_, w * s_);
}

//Divide this by a scalar and return the result
//Modified: 2017-07-03 || Tested: Never
Vector4 Vector4::operator /(const float s_) const{
	if(s_ <= nearZero || s_ >= -nearZero){
		std::cout << "Warning: Attempted division by zero or near-zero! Returning original Vector3" << std::endl;
		return *this;
	}

	return Vector4(x / s_, y / s_, z / s_, w / s_);
}

//Add a Vector2 to this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator +=(const Vector2& v_){
	*this = *this + v_;
}

//Add a Vector3 to this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator +=(const Vector3& v_){
	*this = *this + v_;
}

//Add another Vector4 to this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator +=(const Vector4& v_){
	*this = *this + v_;
}

//Subtract a Vector2 from this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator -=(const Vector2& v_){
	*this = *this - v_;
}

//Subtract a Vector3 from this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator -=(const Vector3& v_){
	*this = *this - v_;
}

//Subtract another Vector4 from this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator -=(const Vector4& v_){
	*this = *this - v_;
}

//Multiply a scalar by this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator *=(const float s_){
	*this = *this * s_;
}

//Divide a scalar by this
//Modified: 2017-07-03 || Tested: Never
void Vector4::operator /=(const float s_){
	//This doesn't need to check for nearZero because the division operator already does
	//If this is changed to not use the division operator then make sure it checks for nearZero
	*this = *this * s_;
}